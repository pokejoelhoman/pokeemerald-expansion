#include "global.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "battle.h"
#include "battle_environment.h"
#include "battle_setup.h"
#include "item.h"
#include "item_use.h"
#include "load_save.h"
#include "main.h"
#include "text.h"
#include "run_johto.h"
#include "trainer_tower.h"
#include "move.h"
#include "party_menu.h"
#include "overworld.h"
#include "constants/maps.h"
#include "constants/event_objects.h"
#include "string_util.h"
#include "constants/songs.h"
#include "test/test.h"

// Seed individual scenarios without randomizing the whole circuit.
static void SetJohto(void)
{
    memset(&RUN, 0, sizeof(RUN));
    RUN.version = RUN_VERSION;
    RUN.region = RUN_REGION_JOHTO;
    RUN.phase = RUN_DRAFT;
    RUN.floor = 1;
}

// Twelve evenly spaced personalities sample every slot in the current
// one-, two-, three-, four- and six-choice pools.
static u32 NaturePoolMask(u32 species)
{
    u32 mask = 0;
    for (u32 i = 0; i < 12; i++)
    {
        u32 personality = 0x0AAAAAAAu + i * 0x15555555u;
        mask |= 1u << RunFavorableNature(species, personality);
    }
    return mask;
}

TEST("Regional natures: all 251 species have shared non-neutral pools")
{
    SetJohto();
    u32 neutral = (1u << NATURE_HARDY) | (1u << NATURE_DOCILE) | (1u << NATURE_SERIOUS)
                | (1u << NATURE_BASHFUL) | (1u << NATURE_QUIRKY);
    for (u32 species = 1; species <= SPECIES_CELEBI; species++)
    {
        RUN.region = RUN_REGION_JOHTO;
        u32 mask = NaturePoolMask(species);
        EXPECT(mask && mask < (1u << NUM_NATURES));
        EXPECT_EQ(mask & neutral, 0);
        if (species <= SPECIES_MEW)
        {
            RUN.region = RUN_REGION_KANTO;
            EXPECT_EQ(NaturePoolMask(species), mask);
        }
    }
    EXPECT_EQ(NaturePoolMask(SPECIES_EEVEE), (1u << NATURE_HASTY) | (1u << NATURE_TIMID)
        | (1u << NATURE_MODEST) | (1u << NATURE_BOLD) | (1u << NATURE_CALM) | (1u << NATURE_NAUGHTY));
    EXPECT_EQ(NaturePoolMask(SPECIES_CHARIZARD), (1u << NATURE_NAIVE) | (1u << NATURE_TIMID)
        | (1u << NATURE_NAUGHTY) | (1u << NATURE_MODEST));
    EXPECT_EQ(NaturePoolMask(SPECIES_SNORLAX), (1u << NATURE_ADAMANT) | (1u << NATURE_CAREFUL) | (1u << NATURE_BRAVE));
    EXPECT_EQ(NaturePoolMask(SPECIES_JOLTEON), 1u << NATURE_TIMID);
}

TEST("Regional natures: wild and shiny offers vary by seed and replay exactly")
{
    static const struct {
        u32 region, seed, species, nature;
        bool32 shiny;
    } cases[] = {
        {RUN_REGION_KANTO, 173, SPECIES_EEVEE, NATURE_BOLD},
        {RUN_REGION_KANTO, 351, SPECIES_EEVEE, NATURE_MODEST},
        {RUN_REGION_JOHTO, 35, SPECIES_EEVEE, NATURE_CALM},
        {RUN_REGION_JOHTO, 56, SPECIES_EEVEE, NATURE_HASTY},
        {RUN_REGION_KANTO, 36118, SPECIES_EEVEE, NATURE_TIMID, TRUE},
        {RUN_REGION_JOHTO, 78813, SPECIES_EEVEE, NATURE_NAUGHTY, TRUE},
        {RUN_REGION_KANTO, 150, SPECIES_SCYTHER, NATURE_JOLLY},
        {RUN_REGION_JOHTO, 127, SPECIES_SCYTHER, NATURE_JOLLY},
        {RUN_REGION_KANTO, 89, SPECIES_POLIWAG, NATURE_NAIVE},
        {RUN_REGION_JOHTO, 102, SPECIES_POLIWAG, NATURE_NAIVE},
        {RUN_REGION_JOHTO, 246, SPECIES_LARVITAR, NATURE_JOLLY},
        {RUN_REGION_JOHTO, 120, SPECIES_PICHU, NATURE_MODEST},
        {RUN_REGION_JOHTO, 89, SPECIES_TYROGUE, NATURE_JOLLY},
        {RUN_REGION_KANTO, 24, SPECIES_CATERPIE, NATURE_MODEST},
        {RUN_REGION_KANTO, 79, SPECIES_MAGIKARP, NATURE_JOLLY},
    };
    u32 index = 0;
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
        PARAMETRIZE { index = i; }
    SetJohto();
    RUN.region = cases[index].region;
    RUN.floor = 2;
    RUN.seed = cases[index].seed;
    RUN.phase = cases[index].shiny ? RUN_DRAFT : RUN_WILD;
    RunGenerateOffers();
    struct Pokemon *mon = &gRunOffers[0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), cases[index].species);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), cases[index].shiny);
    EXPECT_EQ(GetNature(mon), cases[index].nature);
    u32 pid = GetMonData(mon, MON_DATA_PERSONALITY);
    if (RUN.phase == RUN_WILD)
        RUN.phase = RUN_WILD_RECRUIT;
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), pid);
}

TEST("Johto run: all species have consistent stage paths, powers, moves and Emerald abilities")
{
    SetJohto();
    u32 focused = 0, fullOnly = 0, babies = 0, stages = 0, dual = 0;
    for (u32 s = 1; s <= SPECIES_CELEBI; s++)
    {
        const struct JohtoSpecies *entry = &gJohtoSpecies[s];
        focused += entry->pool == JOHTO_BOTH;
        fullOnly += entry->pool == JOHTO_FULL_ONLY;
        babies += entry->isBaby;
        dual += GetSpeciesAbility(s, 1) != ABILITY_NONE;
        EXPECT_EQ(GetSpeciesAbility(s, 2), ABILITY_NONE);
        for (u32 slot = 0; slot < 2; slot++)
        {
            u32 a = GetSpeciesAbility(s, slot);
            EXPECT(a < ABILITIES_COUNT_GEN3 || (s == SPECIES_DITTO && a == ABILITY_IMPOSTER));
        }
        if (entry->pool)
            EXPECT(GetSpeciesAbility(s, 0) != ABILITY_NONE);
        EXPECT(RunSpeciesPower(s, 5) > 0);
        EXPECT(RunSpeciesPower(s, 70) > 0);
        for (const struct LevelUpMove *m = GetSpeciesLevelUpLearnset(s); m->move != LEVEL_UP_MOVE_END; m++)
            EXPECT(m->move > MOVE_NONE && m->move < MOVES_COUNT_GEN3);
        for (const u16 *m = GetSpeciesTeachableLearnset(s); *m != MOVE_UNAVAILABLE; m++)
            EXPECT(*m > MOVE_NONE && *m < MOVES_COUNT_GEN3);
        if (!entry->previous)
            continue;
        stages++;
        EXPECT_EQ(entry->pool, gJohtoSpecies[entry->previous].pool);
        EXPECT_EQ(RunStageAtLevel(s, entry->level), s);
        EXPECT(RunStageAtLevel(s, entry->level - 1) != s);
        EXPECT_EQ(RunBossStageAtLevel(s, entry->bossLevel), s);
        EXPECT(RunBossStageAtLevel(s, entry->bossLevel - 1) != s);
    }
    EXPECT_EQ(focused, 175);
    EXPECT_EQ(fullOnly, 65);
    EXPECT_EQ(babies, 8);
    EXPECT_EQ(stages, 122);
    EXPECT_EQ(dual, 73);
    EXPECT_EQ(RunSpeciesPower(SPECIES_HERACROSS, 5), 235);
    EXPECT_EQ(RunSpeciesPower(SPECIES_TYRANITAR, 20), 205);
    EXPECT_EQ(RunSpeciesPower(SPECIES_TYRANITAR, 25), 193);
    EXPECT_EQ(RunSpeciesPower(SPECIES_TYRANITAR, 100), 145);
    EXPECT_EQ(RunSpeciesPower(SPECIES_TREECKO, 5), 0);
}

TEST("Johto run: species draws use overlapping pools without duplicates, with stable replay and baby bonuses")
{
    u32 batch = 0;
    for (u32 i = 0; i < 16; i++) PARAMETRIZE { batch = i; }
    SetJohto();
    RUN.floor = batch % 2 ? 24 : 1;
    u32 restricted = 0;
    for (u32 seed = 0; seed < 48; seed++)
    {
        RUN.seed = batch * 48 + seed;
        RunGenerateOffers();
        u32 first = GetMonData(&gRunOffers[0], MON_DATA_PERSONALITY);
        for (u32 i = 0; i < 3; i++)
        {
            struct Pokemon *mon = &gRunOffers[i];
            u32 s = GetMonData(mon, MON_DATA_SPECIES);
            EXPECT(s && s <= SPECIES_CELEBI);
            EXPECT(gJohtoSpecies[s].pool || s == SPECIES_CELEBI);
            EXPECT_EQ(RunStageAtLevel(s, RunLevel(RUN.floor)), s);
            EXPECT(s != GetMonData(&gRunOffers[(i + 1) % 3], MON_DATA_SPECIES));
            restricted += gJohtoSpecies[s].pool == JOHTO_FULL_ONLY;
            if (gJohtoSpecies[s].isBaby)
            {
                EXPECT(NaturePoolMask(s) & (1u << GetNature(mon)));
                for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
                    EXPECT(GetMonData(mon, f) >= 24);
            }
        }
        RunGenerateOffers();
        EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_PERSONALITY), first);
    }
    // About 13% of draws, not half. Both pools include focused species.
    EXPECT(restricted > 4 && restricted < 40);
}

TEST("Johto run: wild recruitment reproduces the exact encounter, without Kanto specials")
{
    SetJohto();
    RUN.phase = RUN_WILD;
    RUN.special = SPECIAL_GOLDIE;
    RUN.floor = 2;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
    RunGenerateWild();
    struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][0];
    RUN.phase = RUN_WILD_RECRUIT;
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), GetMonData(&gRunOffers[0], MON_DATA_SPECIES));
    EXPECT_EQ(GetMonData(foe, MON_DATA_IVS), GetMonData(&gRunOffers[0], MON_DATA_IVS));
    EXPECT_EQ(GetMonData(foe, MON_DATA_PERSONALITY), GetMonData(&gRunOffers[0], MON_DATA_PERSONALITY));
    for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
        EXPECT(GetMonData(foe, f) >= 16);
}

TEST("Johto run: friendship evolution needs a boss win and never ordinary friendship or a level")
{
    SetJohto();
    const u16 pairs[][2] = {
        {SPECIES_PICHU, SPECIES_PIKACHU}, {SPECIES_CLEFFA, SPECIES_CLEFAIRY},
        {SPECIES_IGGLYBUFF, SPECIES_JIGGLYPUFF}, {SPECIES_TOGEPI, SPECIES_TOGETIC},
        {SPECIES_GOLBAT, SPECIES_CROBAT}, {SPECIES_CHANSEY, SPECIES_BLISSEY},
    };
    for (u32 i = 0; i < ARRAY_COUNT(pairs); i++)
    {
        u32 s = pairs[i][0];
        struct Pokemon mon;
        CreateMon(&mon, s, 50, 1, OTID_STRUCT_PLAYER_ID);
        u32 maxFriendship = 255;
        SetMonData(&mon, MON_DATA_FRIENDSHIP, &maxFriendship);
        bool32 cancel = TRUE;
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO), SPECIES_NONE);
        EXPECT_EQ(RunJohtoBossEvolution(s, 2), SPECIES_NONE);
        EXPECT_EQ(RunJohtoBossEvolution(s, 3), pairs[i][1]);
        EXPECT_EQ(RunJohtoBossEvolution(s, 25), pairs[i][1]);
        EXPECT_EQ(RunJohtoBossEvolution(s, 29), pairs[i][1]);
        EXPECT_EQ(RunJohtoBossEvolution(s, 30), SPECIES_NONE);
    }
    EXPECT_EQ(RunJohtoBossEvolution(SPECIES_ZUBAT, 3), SPECIES_NONE);
}

TEST("Regional trade evolutions: encounters wait for their tier while Linking Cords work earlier")
{
    static const struct { u8 middle, final, regular, boss; } gates[] = {
        {SPECIES_KADABRA, SPECIES_ALAKAZAM, 30, 25},
        {SPECIES_GRAVELER, SPECIES_GOLEM, 32, 28},
        {SPECIES_HAUNTER, SPECIES_GENGAR, 35, 30},
        {SPECIES_MACHOKE, SPECIES_MACHAMP, 35, 30},
    };
    u32 region = RUN_REGION_KANTO;
    PARAMETRIZE { region = RUN_REGION_KANTO; }
    PARAMETRIZE { region = RUN_REGION_JOHTO; }
    EXPECT(RunStartRegion(region));
    for (u32 i = 0; i < ARRAY_COUNT(gates); i++)
    {
        u32 s = gates[i].final;
        EXPECT_EQ(RunStageAtLevel(s, gates[i].regular - 1), gates[i].middle);
        EXPECT_EQ(RunStageAtLevel(s, gates[i].regular), s);
        EXPECT_EQ(RunBossStageAtLevel(s, gates[i].boss - 1), gates[i].middle);
        EXPECT_EQ(RunBossStageAtLevel(s, gates[i].boss), s);
        struct Pokemon mon;
        bool32 cancel = TRUE;
        CreateMon(&mon, gates[i].middle, gates[i].boss - 1, 1, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_LINKING_CORD, NULL, &cancel, CHECK_EVO), s);
    }
}

TEST("Johto run: item evolutions, branching paths and regional isolation")
{
    SetJohto();
    const u16 paths[][3] = {
        {SPECIES_EEVEE, ITEM_SUN_STONE, SPECIES_ESPEON},
        {SPECIES_EEVEE, ITEM_MOON_STONE, SPECIES_UMBREON},
        {SPECIES_GLOOM, ITEM_SUN_STONE, SPECIES_BELLOSSOM},
        {SPECIES_SUNKERN, ITEM_SUN_STONE, SPECIES_SUNFLORA},
        {SPECIES_POLIWHIRL, ITEM_KINGS_ROCK, SPECIES_POLITOED},
        {SPECIES_SLOWPOKE, ITEM_KINGS_ROCK, SPECIES_SLOWKING},
        {SPECIES_ONIX, ITEM_METAL_COAT, SPECIES_STEELIX},
        {SPECIES_SCYTHER, ITEM_METAL_COAT, SPECIES_SCIZOR},
        {SPECIES_SEADRA, ITEM_DRAGON_SCALE, SPECIES_KINGDRA},
        {SPECIES_PORYGON, ITEM_UPGRADE, SPECIES_PORYGON2},
    };
    for (u32 i = 0; i < ARRAY_COUNT(paths); i++)
    {
        struct Pokemon mon;
        CreateMon(&mon, paths[i][0], 5, 1, OTID_STRUCT_PLAYER_ID);
        bool32 cancel = TRUE;
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, paths[i][1], NULL, &cancel, CHECK_EVO), paths[i][2]);
        EXPECT(GetItemFieldFunc(paths[i][1]) == ItemUseOutOfBattle_EvolutionStone);
        EXPECT_EQ(RunPrice(paths[i][1]), i < 4 ? 2500 : 3000);
    }
    EXPECT_EQ(GetSpeciesType(SPECIES_TOGEPI, 0), TYPE_NORMAL);
    EXPECT_EQ(GetSpeciesType(SPECIES_AZUMARILL, 1), TYPE_WATER);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_DITTO, 0), ABILITY_IMPOSTER);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_SCIZOR, 1), ABILITY_NONE);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_AZUMARILL, 1), ABILITY_HUGE_POWER);
    EXPECT_EQ(RunStageAtLevel(SPECIES_PIKACHU, 5), SPECIES_PICHU);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_KINGDRA, 32), SPECIES_KINGDRA);
    EXPECT_EQ(RunStageAtLevel(SPECIES_KINGDRA, 32), SPECIES_SEADRA);
    EXPECT_EQ(RunStageAtLevel(SPECIES_TYRANITAR, 54), SPECIES_PUPITAR);
    EXPECT_EQ(RunStageAtLevel(SPECIES_TYRANITAR, 55), SPECIES_TYRANITAR);
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RunPrice(ITEM_METAL_COAT), 0);
    EXPECT_EQ(RunStageAtLevel(SPECIES_PIKACHU, 5), SPECIES_PIKACHU);
    EXPECT_EQ(RunSpeciesPower(SPECIES_HERACROSS, 5), 0);
    EXPECT_EQ(RunJohtoBossEvolution(SPECIES_GOLBAT, 3), SPECIES_NONE);
    EXPECT(GetItemFieldFunc(ITEM_METAL_COAT) != ItemUseOutOfBattle_EvolutionStone);
}

TEST("Johto run: Oak never samples player-only species")
{
    SetJohto();
    RUN.phase = RUN_RECRUIT;
    const u16 rejected[] = {SPECIES_CELEBI, SPECIES_RAIKOU, SPECIES_ENTEI, SPECIES_SUICUNE};
    for (u32 i = 0; i < ARRAY_COUNT(rejected); i++)
    {
        CreateMon(&gRunOffers[0], rejected[i], 5, 1, OTID_STRUCT_PLAYER_ID);
        CreateMon(&gRunOffers[1], SPECIES_TOGEPI, 5, 1, OTID_STRUCT_PLAYER_ID);
        RunRecordDeclined(2);
        EXPECT_EQ(RUN.declinedCount, i + 1);
        EXPECT_EQ(RUN.oakTeam[i].species, SPECIES_TOGEPI);
    }
}

TEST("Johto run: Tyrogue chooses its branch at level 20 and Oak follows baby and split lines")
{
    SetJohto();
    CreateMon(&TEAM[0], SPECIES_TYROGUE, 19, 1, OTID_STRUCT_PLAYER_ID);
    TEAM_SIZE = 1;
    EXPECT(!RunChooseTyrogueEvolution(0));
    CreateMon(&TEAM[0], SPECIES_TYROGUE, 20, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT(RunChooseTyrogueEvolution(0));
    RUN.floor = RUN_GAUNTLET;
    const u8 team[] = {SPECIES_PICHU, SPECIES_CHANSEY, SPECIES_ZUBAT, SPECIES_TYROGUE, SPECIES_EEVEE, SPECIES_SCYTHER};
    for (u32 i = 0; i < PARTY_SIZE; i++)
        RUN.oakTeam[i].species = team[i];
    RunGenerateEnemy();
    u32 seen = 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 s = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES);
        switch (s)
        {
        case SPECIES_RAICHU: seen |= 1; break;
        case SPECIES_BLISSEY: seen |= 2; break;
        case SPECIES_CROBAT: seen |= 4; break;
        case SPECIES_HITMONLEE: case SPECIES_HITMONCHAN: case SPECIES_HITMONTOP: seen |= 8; break;
        case SPECIES_VAPOREON: case SPECIES_FLAREON: case SPECIES_JOLTEON:
        case SPECIES_ESPEON: case SPECIES_UMBREON: seen |= 16; break;
        case SPECIES_SCIZOR: seen |= 32; break;
        }
    }
    EXPECT_EQ(seen, 63);
}

TEST("Johto trainers: sixteen distinct classes per seed, no bosses or gauntlet slots")
{
    SetJohto();
    u32 all = 0;
    for (u32 seed = 0; seed < 16; seed++)
    {
        u32 seen = 0, count = 0;
        for (u32 floor = 1; floor <= RUN_END; floor++)
        {
            u32 id = RunJohtoTrainerAt(seed, floor);
            if (floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0)
            {
                EXPECT_EQ(id, JT_COUNT);
                continue;
            }
            EXPECT(id < JT_COUNT);
            EXPECT(!(seen & (1u << id)));
            seen |= 1u << id;
            count++;
        }
        EXPECT_EQ(count, 16);
        all |= seen;
    }
    EXPECT_EQ(all, (1u << JT_COUNT) - 1);
}

TEST("Johto trainers: 232 weighted families, five local exceptions and balanced EV categories")
{
    SetJohto();
    u32 total = 0, exceptions = 0, stats[NUM_STATS] = {};
    for (u32 id = 0; id < JT_COUNT; id++)
    {
        const struct JohtoTrainer *profile = &gJohtoTrainers[id];
        stats[profile->stat]++;
        u32 focused = 0;
        for (u32 i = 0; i < ARRAY_COUNT(profile->families); i++)
        {
            const struct JohtoFamily *f = &profile->families[i];
            if (!f->weight)
                continue;
            total++;
            focused += f->focused;
            u32 first = f->forms[0];
            EXPECT(first != SPECIES_NONE);
            if (f->focused && gJohtoSpecies[first].pool == JOHTO_FULL_ONLY)
            {
                exceptions++;
                EXPECT((id == JT_OFFICER && first == SPECIES_ARCANINE)
                    || (id == JT_BLACKBELT && first == SPECIES_MACHAMP)
                    || (id == JT_FISHER && first == SPECIES_GYARADOS)
                    || ((id == JT_SAGE || id == JT_MEDIUM) && first == SPECIES_GENGAR));
            }
            else
                EXPECT_EQ(f->focused, gJohtoSpecies[first].pool == JOHTO_BOTH);
            for (u32 j = 0; j < ARRAY_COUNT(f->forms) && f->forms[j]; j++)
                EXPECT(gJohtoSpecies[f->forms[j]].pool != JOHTO_UNAVAILABLE);
        }
        EXPECT(focused > 0);
    }
    EXPECT_EQ(total, 232);
    EXPECT_EQ(exceptions, 5);
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(stats[i], 5);
}

TEST("Johto trainers: seeded teams use regional stages, identities, moves and regular payouts")
{
    u32 id = 0;
    for (u32 i = 0; i < JT_COUNT; i++) PARAMETRIZE { id = i; }
    SetJohto();
    const u8 floors[] = {1, 13, 23};
    for (u32 f = 0; f < ARRAY_COUNT(floors); f++)
    {
        u32 floor = floors[f];
        RUN.floor = floor;
        for (RUN.seed = 0; RUN.seed < 1024 && RunJohtoTrainerAt(RUN.seed, floor) != id; RUN.seed++) {}
        EXPECT(RUN.seed < 1024);
        RunGenerateEnemy();
        EXPECT_EQ(gRunOpponent, JOHTO_TRAINER_BASE + id);
        EXPECT(gRunTrainer < 2);
        const struct JohtoTrainer *profile = &gJohtoTrainers[id];
        EXPECT_EQ(GetTrainerTowerOpponentClass(), profile->variants[gRunTrainer].trainerClass);
        EXPECT_EQ(RunPortrait(gRunOpponent, gRunTrainer), profile->variants[gRunTrainer].portrait);
        u8 name[32];
        GetTrainerTowerOpponentName(name);
        EXPECT_EQ(name[0], profile->variants[gRunTrainer].name[0]);
        struct RunRewards rewards = RunCalculateRewards((struct RunBonuses){});
        EXPECT_EQ(rewards.stat, profile->stat);
        EXPECT_EQ(rewards.evGain, 14);
        EXPECT_EQ(rewards.baseMoney, 600 + 70 * floor);
        u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
        EXPECT(count && count <= PARTY_SIZE);
        bool32 attack = FALSE;
        for (u32 i = 0; i < count; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            u32 level = GetMonData(mon, MON_DATA_LEVEL);
            EXPECT(gJohtoSpecies[species].pool != JOHTO_UNAVAILABLE);
            EXPECT_EQ(RunStageAtLevel(species, level), species);
            EXPECT(level <= RunLevel(floor) && level + 2 >= RunLevel(floor));
            EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
                attack |= GetMovePower(move) || move == MOVE_TRANSFORM || move == MOVE_COUNTER || move == MOVE_HIDDEN_POWER;
            }
        }
        EXPECT(attack);
    }
}

TEST("Johto bosses: eight different bosses and regional machine rewards")
{
    static const u16 moves[] = {
        MOVE_FLY, MOVE_FURY_CUTTER, MOVE_ROLLOUT, MOVE_SHADOW_BALL, MOVE_DYNAMIC_PUNCH,
        MOVE_IRON_TAIL, MOVE_ICY_WIND, MOVE_DRAGON_BREATH, MOVE_PSYCHIC, MOVE_TOXIC,
        MOVE_STRENGTH, MOVE_CURSE, MOVE_FIRE_BLAST, MOVE_GIGA_DRAIN, MOVE_STEEL_WING,
        MOVE_SLUDGE_BOMB, MOVE_THUNDER, MOVE_SURF, MOVE_EARTHQUAKE, MOVE_WATERFALL,
    };
    SetJohto();
    RunShuffle();
    u32 seen = 0;
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        u32 id = RunBoss(i * RUN_STAGE_SIZE + 1);
        EXPECT(RunIsJohtoBoss(id));
        EXPECT_EQ(id, RunBoss((i + 1) * RUN_STAGE_SIZE));
        EXPECT(!(seen & (1u << (id - JB_FIRST))));
        seen |= 1u << (id - JB_FIRST);
    }
    EXPECT_EQ(JB_COUNT, 21);
    for (u32 i = 0; i < ARRAY_COUNT(moves); i++)
    {
        u32 item = gRunOpponents[JB_FIRST + i].item;
        EXPECT_EQ(GetItemTMHMMoveId(item), moves[i]);
        EXPECT_EQ(GetTMHMMoveId(GetItemTMHMIndex(item)), moves[i]);
    }
    EXPECT_EQ(gRunOpponents[JB_SILVER].item, ITEM_FULL_RESTORE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_HM06), MOVE_WHIRLPOOL);
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM01), MOVE_FOCUS_PUNCH);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM24), MOVE_THUNDERBOLT);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_HM06), MOVE_ROCK_SMASH);
}

TEST("Johto bosses: all 21 rosters can fight and replay at each of the eight stages")
{
    u32 id = 0, floor = 0;
    for (u32 i = JB_FIRST; i < JB_END; i++)
        for (u32 j = RUN_STAGE_SIZE; j < RUN_GAUNTLET; j += RUN_STAGE_SIZE)
            PARAMETRIZE { id = i; floor = j; }
    SetJohto();
    RUN.floor = floor;
    RUN.seed = id * 0x41C64E6D + floor;
    RUN.bosses[floor / RUN_STAGE_SIZE - 1] = id;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, id);
    EXPECT_EQ(RunPortrait(id, gRunTrainer), gRunOpponents[id].trainer);
    EXPECT_EQ(GetTrainerTowerOpponentClass(), RunJohtoBossClass(id));
    EXPECT(RunJohtoBossEnvironment(id) < BATTLE_ENVIRONMENT_COUNT);
    struct RunRewards rewards = RunCalculateRewards((struct RunBonuses){});
    EXPECT_EQ(rewards.evGain, 20);
    EXPECT_EQ(rewards.baseMoney, 2 * (600 + 70 * floor));
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count >= 2 && count <= PARTY_SIZE);
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 explosive = 0;
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &party[i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT(species && species <= SPECIES_CELEBI && gJohtoSpecies[species].pool != JOHTO_UNAVAILABLE);
        EXPECT(level >= RunLevel(floor) && level <= RunLevel(floor) + 2);
        EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
        if (id == JB_KIMONO_GIRLS)
        {
            EXPECT(count <= 5);
            EXPECT(RunStageAtLevel(species, 1) == SPECIES_EEVEE && species != SPECIES_EEVEE);
            for (u32 j = 0; j < i; j++)
                EXPECT(species != GetMonData(&party[j], MON_DATA_SPECIES));
        }
        else if (id == JB_RED_GYARADOS)
        {
            EXPECT_EQ(species, i ? SPECIES_MAGIKARP : SPECIES_GYARADOS);
            if (!i)
            {
                EXPECT(GetMonData(mon, MON_DATA_IS_SHINY));
                EXPECT_EQ(GetMonData(mon, MON_DATA_IVS), 0x3FFFFFFF);
                EXPECT(GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_MYSTIC_WATER);
            }
        }
        else
        {
            EXPECT_EQ(RunBossStageAtLevel(species, level), species);
            if (!i)
            {
                u32 ace = id == JB_SILVER ? RunSilverStarter(RUN.seed) : gRunOpponents[id].pool[0];
                EXPECT_EQ(species, RunBossStageAtLevel(ace, level));
            }
        }
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
        {
            u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
            explosive += move == MOVE_SELF_DESTRUCT || move == MOVE_EXPLOSION;
            if (move && !CanLearnTeachableMove(species, move))
            {
                const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(species);
                bool32 found = FALSE;
                for (u32 k = 0; list[k].move != LEVEL_UP_MOVE_END && list[k].level <= level; k++)
                    found |= list[k].move == move;
                EXPECT(found);
            }
        }
    }
    EXPECT(explosive <= (id == JB_PETREL ? 1 + (RunLevel(floor) >= 35) : 0));
    RUN.floor++;
    RUN.phase = RUN_RECRUIT;
    RunGenerateOffers();
    for (u32 i = 0; i < 3; i++)
    {
        u32 species = GetMonData(&gRunOffers[i], MON_DATA_SPECIES);
        EXPECT(species && species <= SPECIES_CELEBI);
        if (id == JB_SUDOWOODO)
        {
            EXPECT_EQ(species, SPECIES_SUDOWOODO);
            EXPECT_EQ(GetMonData(&gRunOffers[i], MON_DATA_HELD_ITEM), ITEM_HARD_STONE);
        }
        else if (id != JB_RED_GYARADOS)
            for (u32 j = 0; j < i; j++)
                EXPECT(species != GetMonData(&gRunOffers[j], MON_DATA_SPECIES));
        if (i == 2)
            break;
        u32 index = i;
        while (index < count && GetMonData(&party[index], MON_DATA_PERSONALITY) != GetMonData(&gRunOffers[i], MON_DATA_PERSONALITY))
            index++;
        EXPECT(index < count && (i || !index));
        const u32 fields[] = {MON_DATA_SPECIES, MON_DATA_IVS, MON_DATA_IS_SHINY, MON_DATA_LEVEL,
            MON_DATA_HELD_ITEM, MON_DATA_MOVE1, MON_DATA_MOVE2, MON_DATA_MOVE3, MON_DATA_MOVE4};
        for (u32 j = 0; j < ARRAY_COUNT(fields); j++)
            EXPECT_EQ(GetMonData(&party[index], fields[j]), GetMonData(&gRunOffers[i], fields[j]));
    }
}

TEST("Johto bosses: setup and battle themes follow the seeded opponent")
{
    SetJohto();
    for (u32 id = JB_FIRST; id < JB_END; id++)
    {
        RUN.bosses[0] = id;
        RUN.floor = 1;
        u32 theme = RunSetupMusic();
        if (id == JB_SILVER)
            EXPECT_EQ(theme, MUS_RG_VICTORY_ROAD);
        else
            EXPECT(theme >= MUS_HG_VIOLET && theme <= MUS_HG_ROUTE38);
        RUN.floor = 3;
        EXPECT_EQ(RunSetupMusic(), theme);
        EXPECT_EQ(RunBattleMusic(id), id <= JB_KAREN ? MUS_RG_VS_GYM_LEADER
                : id == JB_SUDOWOODO || id == JB_RED_GYARADOS ? MUS_RG_VS_WILD : MUS_RG_VS_TRAINER);
    }
}

TEST("Johto finale: six regional fights, presentation, rewards and final payout")
{
    static const u16 prizes[] = {ITEM_FULL_RESTORE, ITEM_MAX_REVIVE, ITEM_MAX_REVIVE,
        ITEM_FULL_RESTORE, ITEM_FULL_RESTORE, ITEM_MASTER_BALL};
    static const u16 setup[] = {MUS_RG_PALLET, MUS_RG_VICTORY_ROAD, MUS_HG_POKEMON_LEAGUE,
        MUS_RG_GYM, MUS_HG_BELL_TOWER, MUS_HG_ICE_PATH};
    static const u16 battle[] = {MUS_RG_VS_TRAINER, MUS_RG_VS_TRAINER, MUS_RG_VS_CHAMPION,
        MUS_RG_VS_GYM_LEADER, MUS_RG_VS_LEGEND, MUS_RG_VS_CHAMPION};
    SetJohto();
    // Reset the post-battle preview before checking each current boss.
    RUN.phase = RUN_PREP;
    RunContinue();
    for (u32 i = 0; i < ARRAY_COUNT(prizes); i++)
    {
        RUN.floor = RUN_GAUNTLET + i;
        u32 id = RunBoss(RUN.floor);
        EXPECT_EQ(id, JG_OAK + i);
        EXPECT_EQ(gRunOpponents[id].item, prizes[i]);
        EXPECT_EQ(RunSetupMusic(), setup[i]);
        EXPECT_EQ(RunBattleMusic(id), battle[i]);
        EXPECT(RunJohtoBossEnvironment(id) < BATTLE_ENVIRONMENT_COUNT);
        gRunOpponent = id;
        if (id == JG_RED)
        {
            struct RunRewards rewards = RunCalculateRewards((struct RunBonuses){});
            EXPECT_EQ(rewards.xp, 0);
            EXPECT_EQ(rewards.evGain, 0);
        }
    }
    RUN.region = RUN_REGION_KANTO;
    for (u32 i = 0; i < ARRAY_COUNT(prizes); i++)
        EXPECT_EQ(RunBoss(RUN_GAUNTLET + i), PROF_OAK + i);
}

TEST("Johto finale: team constraints and legal moves across seeds")
{
    u32 floor = 0, seed = 0;
    for (u32 f = 26; f <= 30; f++)
        for (u32 n = 0; n < 16; n++)
            PARAMETRIZE { floor = f; seed = n; }
    SetJohto();
    RUN.floor = floor;
    RUN.seed = seed;
    RunGenerateEnemy();
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT_EQ(count, floor == 29 ? 2 : PARTY_SIZE);
    u32 species[PARTY_SIZE];
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &party[i];
        species[i] = GetMonData(mon, MON_DATA_SPECIES);
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT_EQ(level, floor == 30 ? (i == 0 ? 80 : i <= 2 ? 72 : 74) : floor == 29 ? 75 : RunLevel(floor));
        EXPECT(species[i] && species[i] <= SPECIES_CELEBI);
        if (floor >= 29)
            EXPECT_EQ(GetMonData(mon, MON_DATA_IVS), 0x3FFFFFFF);
        if (floor != 29)
            EXPECT(GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE);
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
        {
            u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
            EXPECT(move != MOVE_NONE);
            for (u32 k = 0; k < j; k++)
                EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + k));
            if (floor == 29)
            {
                EXPECT(move != MOVE_RECOVER && move != MOVE_REST && move != MOVE_GIGA_DRAIN);
                if (j == 0)
                {
                    EXPECT_EQ(move, species[i] == SPECIES_LUGIA ? MOVE_AEROBLAST : MOVE_SACRED_FIRE);
                    continue;
                }
            }
            bool32 legal = CanLearnTeachableMove(species[i], move);
            const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(species[i]);
            for (u32 k = 0; list[k].move != LEVEL_UP_MOVE_END && list[k].level <= level; k++)
                legal |= list[k].move == move;
            EXPECT(legal);
        }
    }
    switch (floor)
    {
    case 26:
        EXPECT_EQ(species[0], SPECIES_CROBAT);
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE1), MOVE_POISON_FANG);
        EXPECT_EQ(species[1], SPECIES_SNEASEL);
        EXPECT_EQ(species[2], SPECIES_GENGAR);
        EXPECT_EQ(species[3], RunSilverStarter(seed));
        EXPECT(species[4] == SPECIES_MAGNETON || species[4] == SPECIES_ELECTABUZZ || species[4] == SPECIES_AMPHAROS);
        EXPECT(species[5] == SPECIES_ALAKAZAM || species[5] == SPECIES_HYPNO || species[5] == SPECIES_ESPEON);
        break;
    case 27:
        EXPECT_EQ(species[0], SPECIES_GYARADOS);
        EXPECT_EQ(species[1], SPECIES_AERODACTYL);
        EXPECT_EQ(species[2], SPECIES_DRAGONITE);
        EXPECT_EQ(species[3], SPECIES_DRAGONITE);
        EXPECT(species[4] == SPECIES_CHARIZARD || species[4] == SPECIES_KINGDRA);
        EXPECT(species[5] == SPECIES_TYRANITAR || species[5] == SPECIES_DRAGONITE || species[5] == SPECIES_KINGDRA);
        EXPECT(species[4] != species[5]);
        EXPECT(GetMonData(&party[2], MON_DATA_MOVE1) != GetMonData(&party[3], MON_DATA_MOVE1));
        break;
    case 28:
    {
        static const u16 aceItems[SPECIES_CELEBI + 1] = {
            [SPECIES_ONIX] = ITEM_LEFTOVERS,
            [SPECIES_STARMIE] = ITEM_MYSTIC_WATER,
            [SPECIES_RAICHU] = ITEM_MAGNET,
            [SPECIES_BELLOSSOM] = ITEM_MIRACLE_SEED,
            [SPECIES_VENOMOTH] = ITEM_LUM_BERRY,
            [SPECIES_ALAKAZAM] = ITEM_TWISTED_SPOON,
            [SPECIES_MAGMAR] = ITEM_CHARCOAL,
            [SPECIES_PIDGEOT] = ITEM_SHARP_BEAK,
        };
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            EXPECT_EQ(species[i], RunJohtoLeaderAt(seed, i));
            EXPECT_EQ(GetMonData(&party[i], MON_DATA_HELD_ITEM), aceItems[species[i]]);
            for (u32 j = 0; j < i; j++)
                EXPECT(RunLeaderPortrait(species[i]) != RunLeaderPortrait(species[j]));
            if (species[i] == SPECIES_ONIX)
            {
                EXPECT_EQ(GetMonData(&party[i], MON_DATA_MOVE1), MOVE_TOXIC);
                EXPECT_EQ(GetMonData(&party[i], MON_DATA_MOVE2), MOVE_PROTECT);
                EXPECT_EQ(GetMonData(&party[i], MON_DATA_MOVE3), MOVE_SANDSTORM);
                EXPECT_EQ(GetMonData(&party[i], MON_DATA_MOVE4), MOVE_EARTHQUAKE);
            }
        }
        break;
    }
    case 29:
        EXPECT(species[0] == SPECIES_LUGIA || species[0] == SPECIES_HO_OH);
        EXPECT_EQ(species[1], species[0] == SPECIES_LUGIA ? SPECIES_HO_OH : SPECIES_LUGIA);
        break;
    case 30:
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_HELD_ITEM), ITEM_LIGHT_BALL);
        EXPECT_EQ(species[0], SPECIES_PIKACHU);
        EXPECT_EQ(species[1], SPECIES_ESPEON);
        EXPECT_EQ(species[2], SPECIES_SNORLAX);
        EXPECT_EQ(species[3], SPECIES_VENUSAUR);
        EXPECT_EQ(species[4], SPECIES_CHARIZARD);
        EXPECT_EQ(species[5], SPECIES_BLASTOISE);
        break;
    }
}

TEST("Johto bosses: every battle name fits the native trainer message buffer")
{
    SetJohto();
    u8 name[32];
    for (u32 id = JB_FIRST; id < JG_END; id++)
    {
        gRunOpponent = id;
        GetTrainerTowerOpponentName(name);
        EXPECT(DoesStringProperlyTerminate(name, TRAINER_NAME_LENGTH + 1));
    }
    for (u32 i = 0; i < 8; i++)
        EXPECT(DoesStringProperlyTerminate(RunLeaderName(RunJohtoLeaderAt(17, i)), TRAINER_NAME_LENGTH + 1));
}

TEST("Johto rewards: regional TM prices, single use and free berry outside the three choices")
{
    SetJohto();
    for (u32 item = ITEM_TM01; item <= ITEM_TM50; item++)
    {
        EXPECT(!GetItemImportance(item));
        EXPECT(GetItemTMHMMoveId(item) != MOVE_NONE);
        EXPECT(GetItemPrice(item) == 2000 || GetItemPrice(item) == 3500 || GetItemPrice(item) == 6000);
    }
    EXPECT_EQ(GetItemPrice(ITEM_TM02), 2000);
    EXPECT_EQ(GetItemPrice(ITEM_TM24), 3500);
    EXPECT_EQ(GetItemPrice(ITEM_TM25), 6000);
    RUN.phase = RUN_ITEM;
    for (RUN.seed = 0; RUN.seed < 12; RUN.seed++)
    {
        RunGenerateOffers();
        EXPECT_EQ(GetItemPocket(gRunBerry), POCKET_BERRIES);
        for (u32 i = 0; i < ARRAY_COUNT(gRunItems); i++)
        {
            EXPECT(GetItemPocket(gRunItems[i]) != POCKET_BERRIES);
            for (u32 j = 0; j < i; j++)
                EXPECT(gRunItems[j] != gRunItems[i]);
        }
    }
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(GetItemPrice(ITEM_TM24), 6000);
    EXPECT_EQ(GetItemPrice(ITEM_TM25), 3500);
}

static bool32 HasLesson(struct RunTutorList *list, u32 move, u32 source)
{
    for (u32 i = 0; i < list->count; i++)
        if (list->moves[i] == move)
            return list->sources[i] == source;
    return FALSE;
}

TEST("Johto tutor: first visit elemental lessons share the same limit as eggs and earlier levels")
{
    SetJohto();
    struct RunTutorList list;
    TEAM_SIZE = 1;
    RUN.phase = RUN_TUTOR;
    CreateMon(&TEAM[0], SPECIES_CYNDAQUIL, 5, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&TEAM[0], &list);
    EXPECT(HasLesson(&list, MOVE_FLAMETHROWER, TUTOR_NPC));
    EXPECT(HasLesson(&list, MOVE_HOWL, TUTOR_EGG));
    EXPECT(!HasLesson(&list, MOVE_EMBER, TUTOR_LEVEL));
    EXPECT(!RunTeachMove(0, MOVE_THUNDERBOLT, 2));
    EXPECT(RunTeachMove(0, MOVE_FLAMETHROWER, 2));
    EXPECT_EQ(RUN.phase, RUN_TUTORED);
    EXPECT(!RunTeachMove(0, MOVE_HOWL, 3));
    RUN.phase = RUN_TUTOR;
    EXPECT(!RunTeachMove(0, MOVE_FLAMETHROWER, 3));
    EXPECT(RunTeachMove(0, MOVE_HOWL, 3));
    CreateMon(&TEAM[0], SPECIES_LANTURN, 5, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&TEAM[0], &list);
    EXPECT(HasLesson(&list, MOVE_ICE_BEAM, TUTOR_NPC));
    EXPECT(HasLesson(&list, MOVE_THUNDERBOLT, TUTOR_NPC));
    CreateMon(&TEAM[0], SPECIES_ESPEON, 60, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&TEAM[0], &list);
    EXPECT(HasLesson(&list, MOVE_WISH, TUTOR_EGG));
    EXPECT(HasLesson(&list, MOVE_BITE, TUTOR_LEVEL));
    EXPECT(!HasLesson(&list, MOVE_WATER_GUN, TUTOR_LEVEL));
}

TEST("Johto tutor: every species fits the scrollable list without duplicate or known moves")
{
    u32 species = 0;
    for (u32 i = 1; i <= SPECIES_CELEBI; i++) PARAMETRIZE { species = i; }
    SetJohto();
    struct Pokemon mon;
    struct RunTutorList list;
    CreateMon(&mon, species, 100, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(list.count < RUN_TUTOR_CAPACITY);
    for (u32 i = 0; i < list.count; i++)
    {
        EXPECT(!MonKnowsMove(&mon, list.moves[i]));
        for (u32 j = 0; j < i; j++)
            EXPECT(list.moves[i] != list.moves[j]);
    }
}

TEST("Regional friendship: Pupitar keeps every Return and Frustration tier as Tyranitar")
{
    u32 wins = 0;
    for (u32 n = 0; n <= 3; n++)
        PARAMETRIZE { wins = n; }
    SetJohto();
    RUN.phase = RUN_READY;
    TEAM_SIZE = 1;
    struct Pokemon *mon = &TEAM[0];
    CreateMon(mon, SPECIES_PUPITAR, 55, 1, OTID_STRUCT_PLAYER_ID);
    SetMonMoveSlot(mon, MOVE_RETURN, 0);
    SetMonMoveSlot(mon, MOVE_FRUSTRATION, 1);
    // Exercise the real victory callback before any move or evolution prompt.
    MainCallback callback = gMain.callback2;
    u32 state = gMain.state;
    u32 outcome = gBattleOutcome;
    gBattleOutcome = B_OUTCOME_WON;
    for (u32 i = 0; i <= wins; i++)
    {
        RUN.floor = i ? i * RUN_STAGE_SIZE : 1;
        RunBattleReturn();
    }
    gMain.callback2 = callback;
    gMain.state = state;
    gBattleOutcome = outcome;
    EXPECT_EQ(GetMonData(mon, MON_DATA_RUN_BOSS_WINS), wins);
    u32 beforeReturn = RunFriendshipPower(mon, MOVE_RETURN);
    u32 beforeFrustration = RunFriendshipPower(mon, MOVE_FRUSTRATION);
    bool32 cancel = TRUE;
    enum Species target = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, DO_EVO);
    EXPECT_EQ(target, SPECIES_TYRANITAR);
    u32 zero = 0;
    SetMonData(mon, MON_DATA_SPECIES, &target);
    SetMonData(mon, MON_DATA_EVOLUTION_TRACKER, &zero);
    CalculateMonStats(mon);
    EvolutionRenameMon(mon, SPECIES_PUPITAR, target);
    SavePlayerParty();
    memset(TEAM, 0, sizeof(TEAM));
    LoadPlayerParty();
    EXPECT_EQ(GetMonData(mon, MON_DATA_RUN_BOSS_WINS), wins);
    EXPECT_EQ(RunFriendshipPower(mon, MOVE_RETURN), beforeReturn);
    EXPECT_EQ(RunFriendshipPower(mon, MOVE_FRUSTRATION), beforeFrustration);
}

TEST("Regional friendship: wins follow fainted and unused party members through evolution, saves and replacement")
{
    u32 region = 0;
    PARAMETRIZE { region = RUN_REGION_KANTO; }
    PARAMETRIZE { region = RUN_REGION_JOHTO; }
    SetJohto();
    RUN.region = region;
    TEAM_SIZE = 2;
    CreateMon(&TEAM[0], SPECIES_PIKACHU, 20, 1, OTID_STRUCT_PLAYER_ID);
    CreateMon(&TEAM[1], SPECIES_BULBASAUR, 20, 1, OTID_STRUCT_PLAYER_ID);
    u32 hp = 0;
    SetMonData(&TEAM[1], MON_DATA_HP, &hp);
    u32 friendship = GetMonData(&TEAM[1], MON_DATA_FRIENDSHIP);
    RUN.phase = RUN_READY;
    RunRecordBossWin(); // Ordinary trainer.
    RUN.floor = 3;
    RUN.phase = RUN_WILD;
    RunRecordBossWin();
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_RUN_BOSS_WINS), 0);
    RUN.phase = RUN_READY;
    RunRecordBossWin();
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_RUN_BOSS_WINS), 1);
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_RUN_BOSS_WINS), 1);
    u32 evolved = SPECIES_IVYSAUR;
    SetMonData(&TEAM[1], MON_DATA_SPECIES, &evolved);
    SavePlayerParty();
    memset(TEAM, 0, sizeof(TEAM));
    LoadPlayerParty();
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_SPECIES), SPECIES_IVYSAUR);
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_RUN_BOSS_WINS), 1);
    struct Pokemon recruit;
    CreateMon(&recruit, SPECIES_EEVEE, 20, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT(RunReplacePartner(0, &recruit));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_RUN_BOSS_WINS), 0);
    const u8 returns[] = {40, 60, 80, 102};
    const u8 frustrations[] = {102, 80, 60, 40};
    for (RUN.floor = RUN_GAUNTLET; RUN.floor <= RUN_END; RUN.floor++)
    {
        u32 stage = min(3, RUN.floor - RUN_GAUNTLET);
        EXPECT_EQ(RunFriendshipPower(&TEAM[0], MOVE_RETURN), returns[stage]);
        EXPECT_EQ(RunFriendshipPower(&TEAM[0], MOVE_FRUSTRATION), frustrations[stage]);
        RunRecordBossWin();
        EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_RUN_BOSS_WINS), min(3, RUN.floor - RUN_GAUNTLET + 1));
        EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_RUN_BOSS_WINS), min(3, RUN.floor - RUN_GAUNTLET + 2));
    }
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_FRIENDSHIP), friendship);
}

#include "test/battle.h"

SINGLE_BATTLE_TEST("Regional friendship: Return and Frustration use opposite boss-win curves in battle", s16 damage)
{
    enum Move move = MOVE_RETURN;
    u8 wins = 0;
    for (u32 n = 0; n < 4; n++)
    {
        PARAMETRIZE { move = MOVE_RETURN; wins = n; }
        PARAMETRIZE { move = MOVE_FRUSTRATION; wins = 3 - n; }
    }
    PARAMETRIZE { move = MOVE_QUICK_ATTACK; }
    PARAMETRIZE { move = MOVE_SWIFT; }
    PARAMETRIZE { move = MOVE_STRENGTH; }
    GIVEN {
        RUN.version = RUN_VERSION;
        PLAYER(SPECIES_WOBBUFFET) { Friendship(0); }
        SetMonData(&PLAYER_PARTY[0], MON_DATA_RUN_BOSS_WINS, &wins);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        for (u32 j = 0; j < 4; j++)
            EXPECT_EQ(results[j * 2].damage, results[j * 2 + 1].damage);
        EXPECT_EQ(results[0].damage, results[8].damage);
        EXPECT_EQ(results[2].damage, results[9].damage);
        EXPECT_EQ(results[4].damage, results[10].damage);
        EXPECT_GT(results[6].damage, results[4].damage);
    }
}

TEST("Johto Mart: all 57 machine descriptions fit the three-line item panel")
{
    u32 item = 0;
    for (u32 i = ITEM_TM01; i <= ITEM_TM50; i++) PARAMETRIZE { item = i; }
    for (u32 i = ITEM_HM01; i <= ITEM_HM07; i++) PARAMETRIZE { item = i; }
    SetJohto();
    const u8 *description = GetItemDescription(item);
    EXPECT(description && *description != EOS);
    EXPECT(GetStringWidth(FONT_NORMAL, description, 0) <= 14 * 8 - 3);
    u32 lines = 1;
    for (; *description != EOS; description++)
        lines += *description == CHAR_NEWLINE;
    EXPECT(lines <= 3);
}

TEST("Johto roaming: three distinct sightings, no collisions and deterministic retries")
{
    u32 block = 0;
    for (u32 i = 0; i < 16; i++) PARAMETRIZE { block = i; }
    SetJohto();
    for (u32 seed = 32 * block; seed < 32 * (block + 1); seed++)
    {
        RUN.seed = seed;
        RunSeedWild();
        u32 species = RunBeastSpecies(), slots = RUN.beastSlots, special = RUN.specialStage;
        EXPECT(!species || (species >= SPECIES_RAIKOU && species <= SPECIES_SUICUNE));
        EXPECT(special <= ARRAY_COUNT(RUN.bosses));
        RUN.phase = RUN_WILD;
        u32 seen = 0;
        for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
        {
            u32 n = RunBeastAppearance();
            if (!n)
                continue;
            seen++;
            EXPECT_EQ(n, seen);
            EXPECT(RunHasWildEncounter(RUN.floor));
            EXPECT(RUN.floor / RUN_STAGE_SIZE + 1 != special);
            RUN.phase = RUN_READY;
            EXPECT_EQ(RunBeastAppearance(), 0);
            RUN.phase = RUN_WILD;
            EXPECT_EQ(RunBeastAppearance(), seen);
        }
        EXPECT_EQ(seen, species ? 3 : 0);
        RunSeedWild();
        EXPECT_EQ(RUN.beastSlots, slots);
        EXPECT_EQ((u32)RUN.specialStage, special);
        EXPECT_EQ(RunBeastSpecies(), species);
    }
}

TEST("Johto roaming: shiny beast and special can coexist without affecting Kanto")
{
    SetJohto();
    RUN.seed = 135;
    RUN.phase = RUN_WILD;
    RunSeedWild();
    for (RUN.floor = 2; RUN.floor < RUN_GAUNTLET && !RunBeastAppearance(); RUN.floor += RUN_STAGE_SIZE) {}
    EXPECT_EQ(RunBeastSpecies(), SPECIES_ENTEI);
    EXPECT(RUN.beastShiny);
    EXPECT(RUN.specialStage);
    EXPECT_EQ(RunBeastAppearance(), 1);
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(RunBeastAppearance(), 0);
    RunSeedWild();
    EXPECT_EQ(RUN.beastSlots, 0);
    EXPECT_EQ((u32)RUN.specialStage, 0);
    EXPECT_EQ((u32)RUN.beastShiny, 0);
}

TEST("Johto roaming: two escapes then one exact recruit with battle moves and stable shininess")
{
    const u16 attacks[] = {MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_SURF};
    for (u32 i = 0; i < 6; i++)
    {
        SetJohto();
        RUN.seed = 43 + i;
        RUN.beast = 1 + i % 3;
        u32 finalFloor = 8 + RUN_STAGE_SIZE * i;
        RUN.beastSlots = 3 | (1u << (finalFloor / RUN_STAGE_SIZE));
        struct Pokemon first;
        RUN.beastShiny = i >= 3;
        RUN.phase = RUN_WILD;
        struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][0];
        for (u32 sighting = 1; sighting <= 3; sighting++)
        {
            RUN.floor = sighting == 1 ? 2 : sighting == 2 ? 5 : finalFloor;
            RunGenerateWild();
            EXPECT_EQ(RunBeastAppearance(), sighting);
            EXPECT_EQ(RunBeastFlees(), sighting < 3);
            EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), SPECIES_RAIKOU + i % 3);
            EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), RunLevel(finalFloor));
            EXPECT(GetMonData(foe, MON_DATA_HP) > 0);
            EXPECT_EQ(GetMonData(foe, MON_DATA_HP), GetMonData(foe, MON_DATA_MAX_HP));
            if (sighting == 1)
                first = *foe;
            EXPECT_EQ(GetMonData(foe, MON_DATA_PERSONALITY), GetMonData(&first, MON_DATA_PERSONALITY));
            EXPECT_EQ(GetMonData(foe, MON_DATA_IVS), GetMonData(&first, MON_DATA_IVS));
            for (u32 f = MON_DATA_MOVE1; f <= MON_DATA_MOVE4; f++)
                EXPECT_EQ(GetMonData(foe, f), GetMonData(&first, f));
            EXPECT_EQ(GetMonData(foe, MON_DATA_IS_SHINY), i >= 3);
        }
        RUN.phase = RUN_WILD_RECRUIT;
        RunGenerateOffers();
        struct Pokemon *offer = &gRunOffers[0];
        EXPECT_EQ(GetMonData(offer, MON_DATA_MOVE1), attacks[i % 3]);
        EXPECT_EQ(GetMonData(offer, MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT_EQ(GetMonData(offer, MON_DATA_IVS), GetMonData(foe, MON_DATA_IVS));
        EXPECT_EQ(GetMonData(offer, MON_DATA_PERSONALITY), GetMonData(foe, MON_DATA_PERSONALITY));
        EXPECT_EQ(GetMonData(offer, MON_DATA_IS_SHINY), i >= 3);
        for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
            EXPECT(GetMonData(offer, f) >= (i >= 3 ? 31 : 16));
        for (u32 f = MON_DATA_MOVE1; f <= MON_DATA_MOVE4; f++)
        {
            u32 move = GetMonData(offer, f);
            EXPECT(move != MOVE_NONE && move != MOVE_ROAR);
            EXPECT_EQ(move, GetMonData(foe, f));
        }
    }
}

TEST("Johto opening: New Bark Town and Elm's lab have separate maps and themes")
{
    const struct MapHeader *town = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_NEW_BARK_TOWN), MAP_NUM(MAP_NEW_BARK_TOWN));
    const struct MapHeader *lab = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_NEW_BARK_TOWN_LAB), MAP_NUM(MAP_NEW_BARK_TOWN_LAB));
    const struct MapHeader *oak = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB), MAP_NUM(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB));
    EXPECT_EQ(town->music, MUS_HG_NEW_BARK);
    EXPECT_EQ(lab->music, MUS_HG_ELM_LAB);
    EXPECT_EQ(oak->music, MUS_RG_OAK_LAB);
    EXPECT(town->mapLayout != lab->mapLayout && lab->mapLayout != oak->mapLayout);
    EXPECT_EQ(lab->events->objectEventCount, 4);
    EXPECT_EQ((u32)lab->events->objectEvents[0].graphicsId, OBJ_EVENT_GFX_ELM);
}

TEST("Regional launch: Johto draft resumes unchanged and a new Kanto run clears its state")
{
    RunChooseRegion();
    EXPECT(RunStartRegion(RUN_REGION_JOHTO));
    EXPECT(RunIsJohto());
    EXPECT(RunCanContinue());
    EXPECT_EQ(RUN.phase, RUN_DRAFT);
    EXPECT_EQ(RUN.floor, 1);
    EXPECT_EQ(RunBoss(RUN_GAUNTLET), JG_OAK);
    EXPECT_EQ(RunBoss(RUN_END), JG_RED);
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        EXPECT(RunIsJohtoBoss(RUN.bosses[i]));
        for (u32 j = 0; j < i; j++)
            EXPECT(RUN.bosses[j] != RUN.bosses[i]);
    }
    RUN.draft = 1;
    RunGenerateOffers();
    u32 pid[ARRAY_COUNT(gRunOffers)];
    for (u32 i = 0; i < ARRAY_COUNT(pid); i++)
        pid[i] = GetMonData(&gRunOffers[i], MON_DATA_PERSONALITY);
    u32 seed = RUN.seed;
    memset(gRunOffers, 0, sizeof(gRunOffers));
    RunContinue();
    EXPECT_EQ(RUN.seed, seed);
    EXPECT_EQ(RUN.draft, 1);
    for (u32 i = 0; i < ARRAY_COUNT(pid); i++)
        EXPECT_EQ(GetMonData(&gRunOffers[i], MON_DATA_PERSONALITY), pid[i]);

    RUN.beastSlots = 7;
    RUN.beast = 1;
    RUN.specialStage = 5;
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT(!RunIsJohto());
    EXPECT_EQ(RUN.beastSlots, 0);
    EXPECT_EQ((u32)RUN.specialStage, 0);
    EXPECT_EQ(RunBoss(RUN_END), FINAL_BOSS);
    EXPECT_EQ(RUN.draft, 0);
}

TEST("Regional launch: a fresh Johto schedule builds all 30 opposing parties")
{
    EXPECT(RunStartRegion(RUN_REGION_JOHTO));
    RUN.phase = RUN_READY;
    for (u32 i = 0; i < PARTY_SIZE; i++)
        RUN.oakTeam[i].species = SPECIES_CHIKORITA + 3 * i;
    for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
    {
        RunGenerateEnemy();
        u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
        EXPECT(count && count <= PARTY_SIZE);
        if (RUN.floor >= RUN_GAUNTLET)
            EXPECT_EQ(gRunOpponent, JG_OAK + RUN.floor - RUN_GAUNTLET);
        else if (RUN.floor % RUN_STAGE_SIZE == 0)
            EXPECT_EQ(gRunOpponent, RUN.bosses[RUN.floor / RUN_STAGE_SIZE - 1]);
        else
            EXPECT(RunIsJohtoTrainer(gRunOpponent));
        for (u32 i = 0; i < count; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            EXPECT(GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE);
            EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
        }
    }
}

TEST("Johto specials: a seeded run has at most one active encounter and never displaces a beast")
{
    SetJohto();
    u32 hits = 0, roster = 0;
    for (u32 seed = 0; seed < 1024; seed++)
    {
        RUN.seed = seed;
        RunSeedWild();
        if (!RUN.specialStage)
        {
            EXPECT_EQ(RUN.special, SPECIAL_NONE);
            continue;
        }
        EXPECT(RUN.special >= SPECIAL_KANTO_END && RUN.special < SPECIAL_JOHTO_END);
        roster |= 1u << (RUN.special - SPECIAL_KANTO_END);
        hits++;
        RUN.phase = RUN_WILD;
        u32 seen = 0;
        for (RUN.floor = 2; RUN.floor < RUN_GAUNTLET; RUN.floor += RUN_STAGE_SIZE)
        {
            if (RunCurrentSpecial())
            {
                EXPECT_EQ(RunCurrentSpecial(), RUN.special);
                EXPECT_EQ(RunBeastAppearance(), 0);
                seen++;
            }
        }
        EXPECT_EQ(seen, 1);
    }
    EXPECT(hits > 200 && hits < 310);
    for (u32 id = SPECIAL_KANTO_END; id < SPECIAL_JOHTO_END; id++)
        if (gRunSpecials[id].species)
            EXPECT(roster & (1u << (id - SPECIAL_KANTO_END)));
}

TEST("Johto specials: replay preserves the partner and its exclusive moves stay recoverable")
{
    u32 id = SPECIAL_QUAGGY;
    for (u32 i = SPECIAL_KANTO_END; i < SPECIAL_JOHTO_END; i++)
        if (gRunSpecials[i].species && i != SPECIAL_OMELETTE)
            PARAMETRIZE { id = i; }
    SetJohto();
    const struct RunSpecialData *data = &gRunSpecials[id];
    RUN.special = id;
    RUN.floor = RunSpecialFloor(id);
    RUN.specialStage = RUN.floor / RUN_STAGE_SIZE + 1;
    EXPECT(RunHasWildEncounter(RUN.floor));
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
    RUN.phase = RUN_WILD;
    EXPECT_EQ(RunCurrentSpecial(), id);
    RunGenerateWild();
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count && count <= PARTY_SIZE);
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    struct Pokemon *foe = &party[count - 1];
    for (u32 i = 0; i + 1 < count; i++)
    {
        EXPECT_EQ(GetMonData(&party[i], MON_DATA_SPECIES), data->support[i]);
        EXPECT(GetMonData(&party[i], MON_DATA_MOVE1) != MOVE_NONE);
    }
    EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), data->species);
    EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), data->fixedLevel ? data->fixedLevel : RunLevel(RUN.floor));
    EXPECT_EQ(GetMonData(foe, MON_DATA_IVS), 0x3FFFFFFF);
    EXPECT_EQ(GetNature(foe), data->nature);
    EXPECT_EQ(GetMonData(foe, MON_DATA_HELD_ITEM), data->item);
    EXPECT(GetMonAbility(foe) != ABILITY_NONE);
    if (id == SPECIAL_SAPLING)
    {
        EXPECT_EQ(count, 3);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_BUG_CATCHER_FRLG);
    }
    if (id == SPECIAL_PICASSO)
    {
        EXPECT_EQ(count, 3);
        for (u32 i = 0; i < 2; i++)
            EXPECT(GetMovePower(GetMonData(&party[i], MON_DATA_MOVE1)) > 0);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_PAINTER_FRLG);
    }
    if (id == SPECIAL_WOBBA)
    {
        EXPECT_EQ(count, 3);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_TEAM_ROCKET_FRLG);
    }
    if (id == SPECIAL_AMPHY)
    {
        EXPECT_EQ(count, 2);
        EXPECT_EQ(GetMonGender(foe), MON_FEMALE);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_LEADER_FRLG);
    }
    if (id == SPECIAL_ONE_PUNCH)
    {
        EXPECT_EQ(count, 2);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_BLACK_BELT_FRLG);
    }
    if (id == SPECIAL_ALPH)
    {
        EXPECT_EQ(count, 5);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_RUIN_MANIAC_FRLG);
    }
    if (id == SPECIAL_QUAGGY)
        EXPECT_EQ(GetMonAbility(foe), ABILITY_UNAWARE);
    if (data->shiny)
        EXPECT(GetMonData(foe, MON_DATA_IS_SHINY));
    u32 base = GetBaseSpecies(data->species);
    EXPECT(base && base <= SPECIES_CELEBI);
    EXPECT(GetSpeciesLevelUpLearnset(data->species) == GetSpeciesLevelUpLearnset(base));
    EXPECT(GetSpeciesTeachableLearnset(data->species) == GetSpeciesTeachableLearnset(base));
    RUN.phase = RUN_WILD_RECRUIT;
    memset(gRunOffers, 0, sizeof(gRunOffers));
    RunGenerateOffers();
    struct Pokemon *mon = &gRunOffers[0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(foe, MON_DATA_PERSONALITY));
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), data->species);
    EXPECT_EQ(GetMonAbility(mon), GetMonAbility(foe));
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        EXPECT_EQ(GetMonData(foe, MON_DATA_MOVE1 + i), data->moves[i]);
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + i), data->moves[i]);
        SetMonMoveSlot(mon, MOVE_NONE, i);
    }
    struct RunTutorList list;
    RunTutorMoves(mon, &list);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        bool32 found = FALSE;
        for (u32 j = 0; j < list.count; j++)
            found |= list.moves[j] == data->moves[i];
        EXPECT(found);
    }
    RunRecordDeclined(3);
    EXPECT_EQ(RUN.declinedCount, 0);
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
}

SINGLE_BATTLE_TEST("Johto specials: Picasso outspeeds a faster Dark foe with Spore")
{
    GIVEN {
        PLAYER(SPECIES_SMEARGLE_PICASSO) { Speed(10); }
        OPPONENT(SPECIES_UMBREON) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPORE); MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, player);
        STATUS_ICON(opponent, sleep: TRUE);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Sap Drain restores half the damage and Sap Sipper absorbs Grass")
{
    s16 damage, healing;
    GIVEN {
        PLAYER(SPECIES_HERACROSS_SAPLING) { MaxHP(500); HP(100); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_SAP_DRAIN); MOVE(opponent, MOVE_ABSORB); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healing);
        ABILITY_POPUP(player, ABILITY_SAP_SIPPER);
    } THEN {
        EXPECT_EQ(GetMovePower(MOVE_SAP_DRAIN), 80);
        EXPECT_EQ(GetMovePower(MOVE_LEECH_LIFE), 20);
        EXPECT_EQ(-healing, damage / 2);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Houdini boosts Psychic damage without boosting Normal", s16 damage)
{
    u32 species, move;
    PARAMETRIZE { species = SPECIES_NOCTOWL; move = MOVE_PSYCHIC; }
    PARAMETRIZE { species = SPECIES_NOCTOWL_HOUDINI; move = MOVE_PSYCHIC; }
    PARAMETRIZE { species = SPECIES_NOCTOWL; move = MOVE_TACKLE; }
    PARAMETRIZE { species = SPECIES_NOCTOWL_HOUDINI; move = MOVE_TACKLE; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Rudolph lowers Attack and takes no Double-Edge recoil")
{
    GIVEN {
        PLAYER(SPECIES_STANTLER_RUDOLPH);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_EDGE); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        HP_BAR(opponent);
        NOT HP_BAR(player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Milkshake enters curled and powers up the first Rollout", s16 damage)
{
    u32 species;
    PARAMETRIZE { species = SPECIES_MILTANK; }
    PARAMETRIZE { species = SPECIES_MILTANK_MILKSHAKE; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_ROLLOUT); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + i);
        EXPECT_EQ((u32)player->volatiles.defenseCurl, i);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Shuckie swaps its actual stats on every entry")
{
    GIVEN {
        PLAYER(SPECIES_SHUCKLE_SHUCKIE) { Attack(21); Defense(233); }
        PLAYER(SPECIES_RATTATA);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DONT_MESS);
        ABILITY_POPUP(player, ABILITY_DONT_MESS);
    } THEN {
        EXPECT(player->volatiles.powerTrick);
        EXPECT_EQ(player->attack, 233);
        EXPECT_EQ(player->defense, 21);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Santa has two 80, two 120 and one 180 power Present rolls", s16 damage)
{
    u32 roll = 0;
    for (u32 j = 0; j < 5; j++)
        PARAMETRIZE { roll = j; }
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_SANTA);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_PRESENT, WITH_RNG(RNG_PRESENT, roll)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, 0);
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_GT(results[2].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
        EXPECT_GT(results[4].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Wobba uses the matching reflection even when the other is selected")
{
    u32 attack, choice, answer;
    PARAMETRIZE { attack = MOVE_WATER_GUN; choice = MOVE_COUNTER; answer = MOVE_MIRROR_COAT; }
    PARAMETRIZE { attack = MOVE_TACKLE; choice = MOVE_MIRROR_COAT; answer = MOVE_COUNTER; }
    s16 taken, dealt;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET_WOBBA);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(opponent, attack); MOVE(player, choice); }
    } SCENE {
        HP_BAR(player, captureDamage: &taken);
        ANIMATION(ANIM_TYPE_MOVE, answer, player);
        HP_BAR(opponent, captureDamage: &dealt);
    } THEN {
        EXPECT_EQ(dealt, taken * 2);
    }
}

TEST("Johto specials: Joey stays unevolved from level 16 to Red at level 27")
{
    SetJohto();
    RUN.floor = 17;
    RUN.special = SPECIAL_JOEY;
    RUN.specialStage = 6;
    RUN.phase = RUN_WILD;
    RunGenerateWild();
    EXPECT_EQ(GetTrainerTowerOpponentClass(), TRAINER_CLASS_YOUNGSTER_FRLG);
    struct Pokemon *mon = &gRunOffers[0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 16);
    EXPECT_EQ(GetMonData(mon, MON_DATA_EXP), RunXP(17));
    EXPECT_EQ(GetMonData(mon, MON_DATA_MAX_HP), 149);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ATK), 114);
    EXPECT_EQ(GetMonAbility(mon), ABILITY_TOP_PERCENTAGE);
    EXPECT_EQ(RunCombatLevel(SPECIES_RATTATA, 16), 16);
    EXPECT_EQ(RunCombatLevel(SPECIES_RATTATA_JOEY, 16), 42);
    EXPECT_EQ(RunCombatLevel(SPECIES_RATTATA_JOEY, 27), 71);
    const u32 *curve = gExperienceTables[GROWTH_TOP_PERCENTAGE];
    for (u32 level = 1; level <= MAX_LEVEL; level++)
        EXPECT(curve[level] > curve[level - 1] && curve[level] < (1u << 21));
    u32 xp = GetMonData(mon, MON_DATA_EXP);
    for (RUN.floor = 17; RUN.floor < RUN_END; RUN.floor++)
    {
        xp += RunXP(RUN.floor + 1) - RunXP(RUN.floor);
        SetMonData(mon, MON_DATA_EXP, &xp);
        CalculateMonStats(mon);
        bool32 cancel = TRUE;
        EXPECT_EQ(GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO), SPECIES_NONE);
    }
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 27);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MAX_HP), 245);
    // Candies advance the real level even after Joey outgrows the run curve.
    for (u32 level = 28; level <= MAX_LEVEL; level++)
    {
        EXPECT(!ExecuteTableBasedItemEffect(mon, ITEM_RARE_CANDY, 0, 0));
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), level);
        EXPECT_EQ(GetMonData(mon, MON_DATA_EXP), curve[level]);
    }
    EXPECT(ExecuteTableBasedItemEffect(mon, ITEM_RARE_CANDY, 0, 0));
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), MAX_LEVEL);
}

SINGLE_BATTLE_TEST("Johto specials: level 16 Joey uses level 42 for damage", s16 damage)
{
    enum Species species;
    u32 level;
    PARAMETRIZE { species = SPECIES_RATTATA; level = 42; }
    PARAMETRIZE { species = SPECIES_RATTATA_JOEY; level = 16; }
    GIVEN {
        PLAYER(species) { Level(level); Attack(114); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_FANG); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

TEST("Johto specials: Santa delivers one reproducible gift only on boss wins")
{
    SetJohto();
    RUN.floor = 3;
    RUN.phase = RUN_READY;
    TEAM_SIZE = 0;
    EXPECT_EQ(RunSantaDelivery(), ITEM_NONE);
    CreateMon(&TEAM[0], SPECIES_DELIBIRD_SANTA, 20, 1, OTID_STRUCT_PLAYER_ID);
    TEAM_SIZE = 1;
    for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
    {
        u32 item = RunSantaDelivery();
        EXPECT_EQ(item != ITEM_NONE, RUN.floor >= RUN_GAUNTLET || RUN.floor % 3 == 0);
        EXPECT_EQ(item, RunSantaDelivery());
    }
    RUN.floor = 6;
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(RunSantaDelivery(), ITEM_NONE);
    TEAM_SIZE = 0;
}

SINGLE_BATTLE_TEST("Johto specials: Amphy gets two stages from Tail Glow and hits through evasion")
{
    GIVEN {
        PLAYER(SPECIES_AMPHAROS_AMPHY);
        OPPONENT(SPECIES_SNORLAX) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_TAIL_GLOW); MOVE(opponent, MOVE_DOUBLE_TEAM); }
        TURN { MOVE(player, MOVE_ZAP_CANNON); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ZAP_CANNON, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Kenya delivers a quarter heal only on the first U-turn")
{
    GIVEN {
        PLAYER(SPECIES_SPEAROW_KENYA) { Speed(100); }
        PLAYER(SPECIES_CHANSEY) { Speed(50); MaxHP(400); HP(100); }
        OPPONENT(SPECIES_SNORLAX) { Speed(140); }
    } WHEN {
        TURN { MOVE(player, MOVE_U_TURN); SEND_OUT(player, 1); MOVE(opponent, MOVE_SPLASH); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_U_TURN); SEND_OUT(player, 1); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_U_TURN, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPLASH, opponent);
    } THEN {
        EXPECT_EQ(player->hp, 200);
        EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_HP), 200);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Pebbles takes less damage per boss victory", s16 damage)
{
    u8 wins = 0;
    for (u8 n = 0; n < 4; n++)
        PARAMETRIZE { wins = n; }
    GIVEN {
        RUN.version = RUN_VERSION;
        PLAYER(SPECIES_PUPITAR_PEBBLES);
        SetMonData(&PLAYER_PARTY[0], MON_DATA_RUN_BOSS_WINS, &wins);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(opponent, MOVE_STRENGTH); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        for (u32 j = 1; j <= 3; j++)
            EXPECT_LT(results[j].damage, results[j-1].damage);
    }
}

SINGLE_BATTLE_TEST("Johto specials: evolved Pebbles gets Attack and Speed after a knockout")
{
    GIVEN {
        PLAYER(SPECIES_TYRANITAR_PEBBLES);
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_BITE); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Johto specials: One Punch strikes four times with each punch")
{
    u32 move;
    PARAMETRIZE { move = MOVE_MACH_PUNCH; }
    PARAMETRIZE { move = MOVE_FIRE_PUNCH; }
    PARAMETRIZE { move = MOVE_ICE_PUNCH; }
    PARAMETRIZE { move = MOVE_THUNDER_PUNCH; }
    GIVEN {
        PLAYER(SPECIES_LEDIAN_ONE_PUNCH);
        OPPONENT(SPECIES_DUSTOX) { Ability(ABILITY_SHIELD_DUST); MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        HP_BAR(opponent);
        HP_BAR(opponent);
        NOT HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Johto specials: Question adapts Hidden Power against a doubly weak target")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_GYARADOS; }
    PARAMETRIZE { species = SPECIES_QUAGSIRE; }
    PARAMETRIZE { species = SPECIES_SCIZOR; }
    GIVEN {
        PLAYER(SPECIES_UNOWN_ALPH);
        OPPONENT(species) { MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        HP_BAR(opponent);
        MESSAGE("It's extremely effective!");
    }
}

TEST("Johto specials: Elm's Egg hatches with its moves and can evolve on the next boss")
{
    SetJohto();
    RUN.floor = 2;
    RUN.specialStage = 1;
    RUN.special = SPECIAL_OMELETTE;
    RUN.phase = RUN_WILD_RECRUIT;
    RunGenerateOffers();
    TEAM[0] = gRunOffers[0];
    TEAM_SIZE = 1;
    EXPECT(GetMonData(&TEAM[0], MON_DATA_IS_EGG));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(RunJohtoBossEvolution(SPECIES_TOGEPI_OMELETTE, 2), SPECIES_NONE);
    struct RunTutorList list;
    RunTutorMoves(&TEAM[0], &list);
    EXPECT_EQ(list.count, 0);
    RUN.floor = 3;
    RUN.phase = RUN_READY;
    gSpecialVar_0x8004 = 0;
    ScriptHatchMon();
    RunRecordBossWin();
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_RUN_BOSS_WINS), 0);
    EXPECT(!GetMonData(&TEAM[0], MON_DATA_IS_EGG));
    EXPECT(GetMonData(&TEAM[0], MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_SPECIES), SPECIES_TOGEPI_OMELETTE);
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_LEVEL), 12);
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_HELD_ITEM), ITEM_SILK_SCARF);
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_IVS), 0x3FFFFFFF);
    EXPECT_EQ(GetNature(&TEAM[0]), NATURE_ADAMANT);
    EXPECT_EQ(GetMonAbility(&TEAM[0]), ABILITY_EGGSTRAVAGANZA);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_MOVE1 + i), gRunSpecials[SPECIAL_OMELETTE].moves[i]);
    EXPECT_EQ(RunJohtoBossEvolution(SPECIES_TOGEPI_OMELETTE, 6), SPECIES_TOGETIC_OMELETTE);
    TEAM_SIZE = 0;
}

SINGLE_BATTLE_TEST("Johto specials: Omelette heals two thirds and hits five times with Barrage")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_TOGEPI_OMELETTE; }
    PARAMETRIZE { species = SPECIES_TOGETIC_OMELETTE; }
    GIVEN {
        PLAYER(species) { MaxHP(300); HP(30); }
        OPPONENT(SPECIES_SNORLAX) { MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_SOFT_BOILED); MOVE(opponent, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_BARRAGE); MOVE(opponent, MOVE_SPLASH); }
    } SCENE {
        HP_BAR(player);
        HP_BAR(opponent);
        HP_BAR(opponent);
        HP_BAR(opponent);
        HP_BAR(opponent);
        HP_BAR(opponent);
        NOT HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->hp, 230);
    }
}

TEST("Run battle terrain and scenery follow the stage boss through trainer fights, wild encounters and the gauntlet")
{
    u32 flags = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    SetJohto();
    RUN.phase = RUN_READY;
    for (u32 region = RUN_REGION_KANTO; region <= RUN_REGION_JOHTO; region++)
    {
        RUN.region = region;
        u32 first = RunIsJohto() ? JB_FIRST : BROCK;
        u32 finale = RunIsJohto() ? JG_OAK : PROF_OAK;
        for (u32 boss = first; boss < finale + RUN_END - RUN_GAUNTLET + 1; boss++)
        {
            RUN.bosses[0] = boss;
            RUN.floor = boss < finale ? RUN_STAGE_SIZE : RUN_GAUNTLET + boss - finale;
            u8 scene = BattleSetup_GetEnvironmentId();
            EXPECT(scene < BATTLE_ENVIRONMENT_COUNT && scene != BATTLE_ENVIRONMENT_FRONTIER);
            EXPECT(gBattleEnvironmentInfo[scene].entry.tilemap && gBattleEnvironmentInfo[scene].entry.tileset);
            EXPECT(gBattleEnvironmentInfo[scene].background.tilemap && gBattleEnvironmentInfo[scene].background.tileset);
            EXPECT(gBattleEnvironmentInfo[scene].palette && gBattleEnvironmentInfo[scene].battleIntroSlide);
            if (RunIsJohto())
                EXPECT_EQ(scene, RunJohtoBossEnvironment(boss));
            if (boss < finale)
            {
                for (RUN.floor = 1; RUN.floor < RUN_STAGE_SIZE; RUN.floor++)
                    EXPECT_EQ(BattleSetup_GetEnvironmentId(), scene);

                RUN.floor = 2;
                RUN.phase = RUN_WILD;
                // Trainer-led specials use both flags. Wild Pokémon and beasts use only the tower flag.
                EXPECT_EQ(BattleSetup_GetEnvironmentId(), scene);
                gBattleTypeFlags = BATTLE_TYPE_TRAINER_TOWER;
                EXPECT_EQ(BattleSetup_GetEnvironmentId(), scene);
                gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
                RUN.phase = RUN_READY;
            }
        }
        RUN.floor = RUN_STAGE_SIZE + 1;
        RUN.bosses[1] = RunIsJohto() ? JB_RED_GYARADOS : MISTY;
        EXPECT_EQ(BattleSetup_GetEnvironmentId(), RunIsJohto() ? BATTLE_ENVIRONMENT_WATER : BATTLE_ENVIRONMENT_POND);
        RUN.phase = RUN_WILD;
        RUN.floor++;
        EXPECT_EQ(BattleSetup_GetEnvironmentId(), RunIsJohto() ? BATTLE_ENVIRONMENT_WATER : BATTLE_ENVIRONMENT_POND);
        if (RunIsJohto())
        {
            RUN.beast = 3;
            RUN.beastSlots = 0x0B;
            EXPECT_EQ(RunBeastAppearance(), 2);
            EXPECT_EQ(BattleSetup_GetEnvironmentId(), BATTLE_ENVIRONMENT_WATER);
        }
        RUN.phase = RUN_WILD_RECRUIT;
        EXPECT_EQ(RunBattleEnvironment(), BATTLE_ENVIRONMENT_COUNT);
        RUN.phase = RUN_READY;
    }
    gBattleTypeFlags = flags;
}
