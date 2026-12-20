#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "data.h"
#include "move.h"
#include "random.h"
#include "trainer_util.h"
#include "run.h"
#include "constants/items.h"
#include "constants/trainers.h"
#include "data/run/kanto.h"

EWRAM_DATA u16 gRunTrainer = 0;
EWRAM_DATA u8 gRunOpponent = 0;
EWRAM_DATA struct Pokemon gRunOffers[3] = {};
EWRAM_DATA u16 gRunItems[3] = {};
static EWRAM_DATA rng_value_t sRandom = RNG_VALUE_EMPTY;

static u32 Roll(u32 count)
{
    // LocalRandom is stubbed to zero by the battle test runner.
#if TESTING
    u32 value = _SFC32_Next(&sRandom) >> 16;
#else
    u32 value = LocalRandom(&sRandom);
#endif
    return (value * count) >> 16;
}

void RunShuffle(void)
{
    RUN.seed = Random32();
    sRandom = LocalRandomSeed(RUN.seed);
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        u32 j = Roll(i + 1);
        RUN.bosses[i] = RUN.bosses[j];
        RUN.bosses[j] = BROCK + i;
    }
}

u32 RunBoss(u32 floor)
{
    return floor >= 96 ? ACE_M + floor - 96 : RUN.bosses[(floor - 1) / 5];
}

static u32 Units(u32 floor)
{
    u32 bosses = floor >= 96 ? 19 + floor - 96 : (floor - 1) / 5;
    return 76 * (5 + bosses) + 42 * (floor - 1 - bosses);
}

u32 RunLevel(u32 floor)
{
    return Units(floor) / 76;
}

u32 RunXP(u32 floor)
{
    u32 level = RunLevel(floor);
    u32 xp = level * level * level;
    return xp + (Units(floor) % 76) * (3 * level * (level + 1) + 1) / 76;
}

void RunApplyBank(struct Pokemon *mon)
{
    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &RUN.evs[i]);
    CalculateMonStats(mon);
}

static void SetMoves(struct Pokemon *mon, u32 species, u32 level, bool32 strong)
{
    const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(species);
    u16 moves[96];
    u32 count = 0;
    for (u32 i = 0; count < ARRAY_COUNT(moves) && list[i].move != LEVEL_UP_MOVE_END && list[i].level <= level; i++)
        moves[count++] = list[i].move;
    if (strong && level >= 66)
    {
        const u16 *tm = GetSpeciesTeachableLearnset(species);
        for (u32 i = 0; tm[i] != MOVE_UNAVAILABLE && count < ARRAY_COUNT(moves); i++)
            moves[count++] = tm[i];
    }
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        u32 best = 0;
        u16 chosen = MOVE_NONE;
        for (u32 i = 0; i < count; i++)
        {
            if (!moves[i])
                continue;
            u32 power = GetMovePower(moves[i]);
            u32 score = 1 + i * 3 + Roll(strong ? 15 : 50);
            if (slot == 0 && power)
                score += 1000;
            if (strong)
            {
                enum Type type = GetMoveType(moves[i]);
                score += min(power, 100) + GetMoveAccuracy(moves[i]) / 4;
                if (power && (GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type))
                    score += 50;
                for (u32 j = 0; j < slot; j++)
                    if (GetMoveType(GetMonData(mon, MON_DATA_MOVE1 + j)) == type)
                        score /= 3;
            }
            if (score > best)
            {
                chosen = moves[i];
                best = score;
            }
        }
        SetMonMoveSlot(mon, chosen, slot);
        for (u32 i = 0; i < count; i++)
            if (moves[i] == chosen)
                moves[i] = MOVE_NONE;
    }
}

static void Generate(struct Pokemon *mon, u32 species, u32 level, bool32 player, bool32 strong)
{
    u32 shiny = Roll(1024) == 0;
    u32 pid = Roll(65536) << 16;
    pid |= Roll(65536);
    if (shiny)
    {
        // Weight each offensive stat by whether the species gets Gen 3 STAB.
        u32 physical = GetSpeciesBaseStat(species, STAT_ATK);
        u32 special = GetSpeciesBaseStat(species, STAT_SPATK);
        for (u32 i = 0; i < 2; i++)
        {
            enum Type type = GetSpeciesType(species, i);
            if (i && type == GetSpeciesType(species, 0))
                break;
            if (gTypesInfo[type].damageCategory == DAMAGE_CATEGORY_PHYSICAL)
                physical += 20;
            else
                special += 20;
        }
        ModifyPersonalityForNature(&pid, physical > special ? NATURE_ADAMANT : NATURE_MODEST);
    }
    CreateMon(mon, species, level, pid, player ? OTID_STRUCT_PLAYER_ID : OTID_STRUCT_PRESET(RUN.seed));
    u32 ivs = Roll(32768) << 15;
    ivs |= Roll(32768);
    if (shiny)
        ivs = 0x3FFFFFFF;
    SetMonData(mon, MON_DATA_IVS, &ivs);
    SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    SetMoves(mon, species, level, strong);
    if (player)
        RunApplyBank(mon);
    else
    {
        // Match the native trainer party builder's opt-out values.
        u32 blocked = BLOCK_AI_DYNAMAX;
        SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &blocked);
        blocked = TYPE_MYSTERY;
        SetMonData(mon, MON_DATA_TERA_TYPE, &blocked);
        CalculateMonStats(mon);
    }
    u32 hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

u32 RunStageAtLevel(u32 species, u32 level)
{
    while (sStage[species].level > level)
        species = sStage[species].previous;
    return species;
}

void RunGenerateOffers(void)
{
    static const u16 prizes[] =
    {
        ITEM_LEFTOVERS, ITEM_QUICK_CLAW, ITEM_LUM_BERRY, ITEM_SITRUS_BERRY, ITEM_CHESTO_BERRY,
        ITEM_SHELL_BELL, ITEM_CHARCOAL, ITEM_MYSTIC_WATER, ITEM_MAGNET, ITEM_MIRACLE_SEED,
        ITEM_BLACK_BELT, ITEM_NEVER_MELT_ICE, ITEM_TWISTED_SPOON, ITEM_SHARP_BEAK, ITEM_SILK_SCARF,
        ITEM_HARD_STONE, ITEM_SOFT_SAND, ITEM_POISON_BARB, ITEM_SPELL_TAG, ITEM_METAL_COAT,
        ITEM_DRAGON_FANG, ITEM_FOCUS_BAND, ITEM_CHOICE_BAND, ITEM_SCOPE_LENS, ITEM_PERSIM_BERRY,
    };
    u16 items[ARRAY_COUNT(prizes)];
    u8 choices[151];
    u32 count = 0, level = RunLevel(RUN.floor);
    sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x9E3779B9) ^ (RUN.draft * 0x51ED270B));
    memcpy(items, prizes, sizeof(items));
    for (u32 s = 1; s <= SPECIES_MEW; s++)
        if (RunStageAtLevel(s, level) == s && (s < SPECIES_ARTICUNO || (s >= SPECIES_DRATINI && s <= SPECIES_DRAGONITE)))
            choices[count++] = s;
    for (u32 i = 0; i < 3; i++)
    {
        u32 j = Roll(ARRAY_COUNT(prizes) - i);
        gRunItems[i] = items[j];
        items[j] = items[ARRAY_COUNT(prizes) - 1 - i];
    }
    bool32 allowMew = TRUE;
    for (u32 i = 0; i < 3; i++)
    {
        u32 j = Roll(count + allowMew);
        u32 species = SPECIES_MEW;
        if (j == count && Roll(2) == 0)
            j = Roll(count);
        if (j == count)
            allowMew = FALSE;
        else
        {
            species = choices[j];
            choices[j] = choices[--count];
        }
        Generate(&gRunOffers[i], species, level, TRUE, FALSE);
    }
}

void RunGenerateEnemy(void)
{
    static const u8 minCount[] = {2,2,3,3,4}, maxCount[] = {2,3,4,5,6};
    static const u8 bossCount[] = {3,3,4,5,5}, finale[] = {5,5,3,6,1};
    static const u16 champions[] = {TRAINER_CHAMPION_FIRST_SQUIRTLE, TRAINER_CHAMPION_FIRST_BULBASAUR, TRAINER_CHAMPION_FIRST_CHARMANDER};
    u32 floor = RUN.floor, level = RunLevel(floor);
    u32 tier = (level > 12) + (level > 25) + (level > 40) + (level > 54);
    bool32 boss = floor >= 96 || floor % 5 == 0;
    sRandom = LocalRandomSeed(RUN.seed + floor * 0x85EBCA6B);
    u32 id = gRunOpponent = boss ? RunBoss(floor) : Roll(BROCK);
    const struct Encounter *enc = &gRunOpponents[id];
    u32 count;
    gRunTrainer = enc->trainer;
    if (!boss)
    {
        const u16 *ids = sTrainers[id];
        u32 n = 0;
        while (ids[n])
            n++;
        gRunTrainer = ids[Roll(n)];
        count = minCount[tier] + Roll(1 + maxCount[tier] - minCount[tier]);
    }
    else if (floor >= 96)
        count = finale[floor - 96];
    else
        count = bossCount[tier] + ((tier == 1 || tier == 2 || tier == 4) ? Roll(2) : 0);

    u8 pool[10];
    memcpy(pool, enc->pool, sizeof(pool));
    u32 size = 0;
    while (size < ARRAY_COUNT(pool) && pool[size])
        size++;
    if (id == ANNE || id == BLUE_SILPH || id == CHAMPION)
    {
        const struct TrainerMon *party = gTrainers[DIFFICULTY_NORMAL][champions[RUN.seed % 3]].party;
        if (id == CHAMPION)
            for (u32 i = 0; i < 6; i++)
                pool[i] = party[i].species;
        else
        {
            pool[0] = party[5].species;
            if (id == BLUE_SILPH)
            {
                pool[3] = party[3].species;
                pool[4] = party[4].species;
                size = 5;
            }
        }
    }
    if (id < ACE_M && id != GHOST_BOSS)
        for (u32 i = size - 1; i > (u32)boss; i--)
        {
            u32 j = boss + Roll(i + 1 - boss);
            u8 tmp = pool[i];
            pool[i] = pool[j];
            pool[j] = tmp;
        }
    ZeroEnemyPartyMons();
    for (u32 i = 0; i < count; i++)
    {
        u32 species = pool[i % size];
        u32 lvl = level;
        bool32 strong = boss || count == minCount[tier];
        if (boss)
            lvl += i == 0 ? 2 : Roll(2);
        else if (!strong)
            lvl = max(5, level - Roll(1 + count - minCount[tier]));
        species = RunStageAtLevel(species, lvl);
        if (!strong && sStage[species].previous && Roll(5) == 0)
            species = sStage[species].previous;
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        Generate(mon, species, lvl, FALSE, strong);
        if (boss && Roll(100) < 15)
        {
            u16 item = lvl < 20 ? ITEM_ORAN_BERRY : ITEM_SITRUS_BERRY;
            SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        }
    }
    gPartiesCount[B_TRAINER_OPPONENT_A] = count;
}
