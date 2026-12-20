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
#include "data/run/kanto_power.h"

EWRAM_DATA u16 gRunTrainer = 0;
EWRAM_DATA u8 gRunOpponent = 0;
EWRAM_DATA struct Pokemon gRunOffers[3] = {};
EWRAM_DATA u16 gRunItems[3] = {};
EWRAM_DATA u16 gRunBerry = ITEM_NONE;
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
    u32 shiny = Roll(512) == 0;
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

u32 RunPickupItem(void)
{
    static const u16 items[] = {
        ITEM_SUPER_POTION, ITEM_HYPER_POTION, ITEM_FULL_HEAL, ITEM_REVIVE,
        ITEM_LUM_BERRY, ITEM_SITRUS_BERRY, ITEM_LEPPA_BERRY,
    };
    // One reproducible roll per victory, independent of enemy and reward rolls.
    sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x27D4EB2D));
    if (Roll(10) != 0)
        return ITEM_NONE;
    return items[Roll(ARRAY_COUNT(items))];
}

void RunGenerateOffers(void)
{
    static const u16 boosts[] = {
        ITEM_CHARCOAL, ITEM_MYSTIC_WATER, ITEM_MAGNET, ITEM_MIRACLE_SEED,
        ITEM_BLACK_BELT, ITEM_NEVER_MELT_ICE, ITEM_TWISTED_SPOON, ITEM_SHARP_BEAK, ITEM_SILK_SCARF,
        ITEM_HARD_STONE, ITEM_SOFT_SAND, ITEM_POISON_BARB, ITEM_SPELL_TAG, ITEM_METAL_COAT,
        ITEM_DRAGON_FANG, ITEM_SILVER_POWDER, ITEM_BLACK_GLASSES,
    };
    static const u16 utility[] = {
        ITEM_LEFTOVERS, ITEM_QUICK_CLAW, ITEM_SHELL_BELL, ITEM_FOCUS_BAND, ITEM_CHOICE_BAND,
        ITEM_SCOPE_LENS, ITEM_KINGS_ROCK, ITEM_BRIGHT_POWDER, ITEM_WHITE_HERB, ITEM_MENTAL_HERB,
        ITEM_AMULET_COIN, ITEM_EXP_SHARE, ITEM_MACHO_BRACE, ITEM_LUCKY_EGG,
    };
    static const u16 berries[] = {
        ITEM_LUM_BERRY, ITEM_SITRUS_BERRY, ITEM_CHESTO_BERRY, ITEM_PERSIM_BERRY,
        ITEM_LIECHI_BERRY, ITEM_GANLON_BERRY, ITEM_SALAC_BERRY, ITEM_PETAYA_BERRY,
        ITEM_APICOT_BERRY, ITEM_LANSAT_BERRY, ITEM_STARF_BERRY,
    };
    u8 choices[151];
    u32 count = 0, level = RunLevel(RUN.floor);
    sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x9E3779B9) ^ (RUN.draft * 0x51ED270B));
    for (u32 s = 1; s <= SPECIES_MEW; s++)
        if (RunStageAtLevel(s, level) == s && (s < SPECIES_ARTICUNO || (s >= SPECIES_DRATINI && s <= SPECIES_DRAGONITE)))
            choices[count++] = s;
    // Skip the first index on the second draw. Keep three rolls before recruitment.
    u32 first = Roll(ARRAY_COUNT(boosts));
    u32 second = Roll(ARRAY_COUNT(boosts) - 1);
    gRunItems[0] = boosts[first];
    gRunItems[1] = boosts[second + (second >= first)];
    gRunItems[2] = utility[Roll(ARRAY_COUNT(utility))];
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
    gRunBerry = berries[Roll(ARRAY_COUNT(berries))];
}

u32 RunSpeciesPower(u32 species, u32 level)
{
    static const u8 levels[] = {5, 20, 35, 70};
    if (species > SPECIES_MEW)
        return 0;
    const u8 *power = sPower[species];
    if (level <= levels[0])
        return power[0];
    for (u32 i = 1; i < ARRAY_COUNT(levels); i++)
    {
        if (level <= levels[i])
        {
            u32 span = levels[i] - levels[i - 1];
            u32 offset = level - levels[i - 1];
            return (power[i - 1] * (span - offset) + power[i] * offset + span / 2) / span;
        }
    }
    return power[ARRAY_COUNT(levels) - 1];
}

static bool32 SharesFamilySlot(u32 id, u32 species)
{
    if (id == BLACK_BELT)
        return species == SPECIES_HITMONLEE || species == SPECIES_HITMONCHAN;
    if (id == COOLTRAINER)
        return species == SPECIES_VAPOREON || species == SPECIES_JOLTEON || species == SPECIES_FLAREON;
    return FALSE;
}

// Build a weighted candidate order before resolving levels or evolutions.
// Common lines may recur at reduced odds. A rare addition gets one chance.
static u32 OrderFamilies(u8 *pool, u32 size, u32 id)
{
    if (id > KOICHI)
        return size; // Snorlax, the ghost and the finale have scripted pools.

    u8 families[ARRAY_COUNT(gRunOpponents[0].pool)];
    u8 weights[ARRAY_COUNT(families)];
    u8 uses[ARRAY_COUNT(families)] = {};
    memcpy(families, pool, sizeof(families));
    memcpy(weights, sFamilyWeights[id], sizeof(weights));
    u32 count = id == KOICHI ? 2 : (id >= BROCK);
    for (u32 i = 0; i < count; i++)
        uses[i]++;

    while (count < ARRAY_COUNT(families))
    {
        u32 total = 0;
        for (u32 i = 0; i < size; i++)
            total += weights[i];
        if (total == 0)
            break;

        u32 roll = Roll(total);
        u32 pick = 0;
        while (roll >= weights[pick])
            roll -= weights[pick++];
        pool[count++] = families[pick];
        uses[pick]++;
        u32 weight = sFamilyWeights[id][pick];
        u32 maxUses = weight >= 30 ? 3 : weight >= 12 ? 2 : 1;
        weights[pick] = uses[pick] >= maxUses ? 0 : weight / (1 + uses[pick]);

        // Black Belts share one Hitmon slot. The Cooltrainer's Eevee
        // branches likewise represent a single family.
        if (SharesFamilySlot(id, families[pick]))
        {
            for (u32 i = 0; i < size; i++)
                if (SharesFamilySlot(id, families[i]))
                    weights[i] = 0;
        }
    }
    return count;
}

struct EnemyPick
{
    u8 species, level;
};

static u32 PlanEnemyTeam(struct EnemyPick *team, const u8 *pool, u32 size, u32 level, bool32 boss)
{
    // Grow from roughly two ordinary opponents to five. Bosses get an extra slot's worth.
    u32 budget = 180 + 4 * (level - 5) + Roll(21) + (boss ? 90 : 0);
    if (level > 20)
        budget += 2 * (level - 20);
    u32 limit = min(PARTY_SIZE, 3 + boss + (level >= 20) + (level >= 35) + (level >= 50));
    u32 count = 0, spent = 0;

    // Always keep the shuffled lead or signature ace. Try cheaper alternatives when
    // a support would overspend. Only cycle narrow pools after using every entry.
    for (u32 i = 0; count < limit && spent * 10 < budget * 9; i++)
    {
        if (i % size == 0 && count < i)
            break;
        u32 lvl = level;
        if (boss)
            lvl += count == 0 ? 2 : Roll(2);
        else if (count != 0)
        {
            lvl -= Roll(3);
            lvl = max(5, lvl);
        }
        u32 species = RunStageAtLevel(pool[i % size], lvl);
        if (!boss && count != 0 && sStage[species].previous && Roll(5) == 0)
            species = sStage[species].previous;

        // Account for actual level differences separately from the form's rating.
        u32 cost = RunSpeciesPower(species, lvl) * (100 + 5 * lvl - 5 * level) / 100;
        if (count != 0 && spent + cost > budget + budget / 12)
            continue;
        team[count++] = (struct EnemyPick){species, lvl};
        spent += cost;
    }
    return count;
}

void RunGenerateEnemy(void)
{
    static const u8 finale[] = {5,5,3,6,1};
    static const u16 champions[] = {TRAINER_CHAMPION_FIRST_SQUIRTLE, TRAINER_CHAMPION_FIRST_BULBASAUR, TRAINER_CHAMPION_FIRST_CHARMANDER};
    u32 floor = RUN.floor, level = RunLevel(floor);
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
    }

    u8 pool[ARRAY_COUNT(enc->pool)];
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
    size = OrderFamilies(pool, size, id);
    struct EnemyPick team[PARTY_SIZE];
    if (floor >= 96)
    {
        // The finale has fixed rosters. Give the level bonus to weaker supports.
        count = finale[floor - 96];
        for (u32 i = 0; i < count; i++)
        {
            u32 bonus = i == 0 ? 2 : (RunSpeciesPower(pool[i], level) <= 110);
            team[i] = (struct EnemyPick){pool[i], level + bonus};
        }
    }
    else
        count = PlanEnemyTeam(team, pool, size, level, boss);

    ZeroEnemyPartyMons();
    bool32 strong = boss || count <= 2 + (level > 25) + (level > 54);
    for (u32 i = 0; i < count; i++)
    {
        u32 species = team[i].species, lvl = team[i].level;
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
