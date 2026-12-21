#include "global.h"
#include "battle.h"
#include "battle_gimmick.h"
#include "battle_util.h"
#include "data.h"
#include "item.h"
#include "move.h"
#include "overworld.h"
#include "constants/maps.h"
#include "run.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/songs.h"

TEST("Kanto run: reference curve and shuffled boss schedule")
{
    RunShuffle();
    u32 seen = 0, xp = 0;
    for (u32 f = 1; f <= 99; f++)
    {
        EXPECT(RunXP(f + 1) > RunXP(f));
        xp += RunXP(f + 1) - RunXP(f);
        if (f % 5 == 0)
        {
            EXPECT_EQ(RunBoss(f - 4), RunBoss(f));
            seen |= 1u << (RunBoss(f) - BROCK);
        }
    }
    EXPECT_EQ(seen, (1u << 19) - 1);
    EXPECT_EQ(RunBoss(96), ACE_M);
    EXPECT_EQ(RunBoss(97), ACE_F);
    EXPECT_EQ(RunBoss(98), BIRDS);
    EXPECT_EQ(RunBoss(99), CHAMPION);
    EXPECT_EQ(RunBoss(100), FINAL_BOSS);
    EXPECT_EQ(xp, 342875);
    EXPECT_EQ(RunLevel(1), 5);
    EXPECT_EQ(RunLevel(95), 65);
    EXPECT_EQ(RunLevel(100), 70);
}

TEST("Kanto run: Gen 3 rules and unavailable player gimmicks")
{
    RunStart();
    EXPECT_EQ(GetSpeciesType(SPECIES_CLEFABLE, 0), TYPE_NORMAL);
    EXPECT_EQ(GetBattleMoveCategory(MOVE_SHADOW_BALL), DAMAGE_CATEGORY_PHYSICAL);
    EXPECT_EQ(GetBattleMoveCategory(MOVE_BITE), DAMAGE_CATEGORY_SPECIAL);
    EXPECT_EQ(B_METRONOME_MOVES, GEN_3);
    EXPECT_EQ(B_BADGE_BOOST, GEN_3);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsBattleStyle, OPTIONS_BATTLE_STYLE_SET);
    EXPECT(!P_MEGA_EVOLUTIONS && !P_GIGANTAMAX_FORMS && !P_TERA_FORMS);
    EXPECT(!HasPlayerUnlockedGimmick(GIMMICK_MEGA));
    EXPECT(!HasPlayerUnlockedGimmick(GIMMICK_Z_MOVE));
    EXPECT(!HasPlayerUnlockedGimmick(GIMMICK_DYNAMAX));
    EXPECT(!HasPlayerUnlockedGimmick(GIMMICK_TERA));
}

TEST("Kanto run: generated teams and opponent gimmick locks")
{
    u32 floor = 0;
    for (u32 i = 1; i <= 100; i++) PARAMETRIZE { floor = i; }
    RunShuffle();
    RUN.floor = floor;
    RunGenerateEnemy();
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count >= 1 && count <= 6);
    if (floor >= 96)
    {
        const u8 counts[] = {5, 5, 3, 6, 1};
        EXPECT_EQ(count, counts[floor - 96]);
    }
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        u32 held = GetMonData(mon, MON_DATA_HELD_ITEM);
        EXPECT_EQ(RunStageAtLevel(species, GetMonData(mon, MON_DATA_LEVEL)), species);
        EXPECT(species >= 1 && species < SPECIES_MEW);
        EXPECT_EQ(species == SPECIES_MEWTWO, floor == 100);
        EXPECT_EQ(species >= SPECIES_ARTICUNO && species <= SPECIES_MOLTRES, floor == 98);
        EXPECT_EQ(GetMonData(mon, MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
        EXPECT_EQ(GetMonData(mon, MON_DATA_TERA_TYPE), TYPE_MYSTERY);
        EXPECT(held == ITEM_NONE || (gRunOpponent >= BROCK && (held == ITEM_ORAN_BERRY || held == ITEM_SITRUS_BERRY)));
        EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
        if (species == SPECIES_CHARIZARD)
            EXPECT(GetMonData(mon, MON_DATA_LEVEL) >= 36);
    }
}

TEST("Kanto run: recruitment keeps the bank, species limits and deterministic offers")
{
    u32 seed = 0;
    for (u32 i = 0; i < 64; i++) PARAMETRIZE { seed = i; }
    RUN.seed = seed;
    RUN.floor = 1 + seed;
    RUN.evs[STAT_DEF] = 42;
    RunGenerateOffers();
    struct Pokemon first = gRunOffers[0];
    for (u32 i = 0; i < 3; i++)
    {
        struct Pokemon *mon = &gRunOffers[i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        EXPECT_EQ(RunStageAtLevel(species, RunLevel(RUN.floor)), species);
        EXPECT(species >= 1 && species <= SPECIES_MEW);
        EXPECT(species != SPECIES_MEWTWO && (species < SPECIES_ARTICUNO || species > SPECIES_MOLTRES));
        EXPECT_EQ(GetMonData(mon, MON_DATA_DEF_EV), 42);
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), RunLevel(RUN.floor));
        EXPECT(species != GetMonData(&gRunOffers[(i + 1) % 3], MON_DATA_SPECIES));
        EXPECT(gRunItems[i] != gRunItems[(i + 1) % 3]);
        EXPECT(GetItemHoldEffect(gRunItems[i]) != HOLD_EFFECT_Z_CRYSTAL);
    }
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(&first, MON_DATA_PERSONALITY), GetMonData(&gRunOffers[0], MON_DATA_PERSONALITY));
    EXPECT_EQ(GetMonData(&first, MON_DATA_IVS), GetMonData(&gRunOffers[0], MON_DATA_IVS));
}

TEST("Kanto run: FireRed machines and evolutions")
{
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM03), MOVE_WATER_PULSE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM39), MOVE_ROCK_TOMB);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_HM03), MOVE_SURF);
    EXPECT_EQ(gRunOpponents[AGATHA].item, ITEM_TM30);
    EXPECT_EQ(GetItemTMHMMoveId(gRunOpponents[AGATHA].item), MOVE_SHADOW_BALL);
    const u16 species[] = {SPECIES_KADABRA, SPECIES_MACHOKE, SPECIES_GRAVELER, SPECIES_HAUNTER};
    const u16 targets[] = {SPECIES_ALAKAZAM, SPECIES_MACHAMP, SPECIES_GOLEM, SPECIES_GENGAR};
    struct Pokemon mon;
    bool32 cancel = FALSE;
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        CreateMon(&mon, species[i], 40, 1, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_LINKING_CORD, NULL, &cancel, CHECK_EVO), targets[i]);
    }
    CreateMon(&mon, SPECIES_GOLBAT, 40, 1, OTID_STRUCT_PLAYER_ID);
    u32 friendship = 255;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &friendship);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO), SPECIES_NONE);
}

TEST("Kanto run: every shuffled boss can open or close the circuit")
{
    u32 id = 0, floor = 0;
    for (u32 i = BROCK; i <= GHOST_BOSS; i++)
    {
        PARAMETRIZE { id = i; floor = 5; }
        PARAMETRIZE { id = i; floor = 95; }
    }
    RUN.seed = 300 + id;
    RUN.floor = floor;
    RUN.bosses[floor / 5 - 1] = id;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, id);
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT(level >= RunLevel(floor) && level <= RunLevel(floor) + 2);
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        EXPECT(species > 0 && species < SPECIES_MEWTWO);
        if (id == SLEEPER)
            EXPECT_EQ(species, SPECIES_SNORLAX);
        if (id == GHOST_BOSS && floor == 5)
            EXPECT(species == SPECIES_CUBONE || species == SPECIES_GASTLY);
    }
}

TEST("Kanto run: stone evolutions unlock at their intended power tier")
{
    static const u8 levels[SPECIES_MEW + 1] =
    {
        [SPECIES_WIGGLYTUFF] = 25,
        [SPECIES_RAICHU] = 30, [SPECIES_CLEFABLE] = 30,
        [SPECIES_NIDOQUEEN] = 32, [SPECIES_NIDOKING] = 32, [SPECIES_VILEPLUME] = 32,
        [SPECIES_POLIWRATH] = 32, [SPECIES_VICTREEBEL] = 32,
        [SPECIES_NINETALES] = 35, [SPECIES_FLAREON] = 35,
        [SPECIES_CLOYSTER] = 38, [SPECIES_EXEGGUTOR] = 38,
        [SPECIES_VAPOREON] = 38, [SPECIES_JOLTEON] = 38,
        [SPECIES_ARCANINE] = 40, [SPECIES_STARMIE] = 40,
    };
    for (u32 species = 1; species <= SPECIES_MEW; species++)
    {
        if (!levels[species])
            continue;
        EXPECT(RunStageAtLevel(species, 5) != species);
        EXPECT(RunStageAtLevel(species, levels[species] - 1) != species);
        EXPECT_EQ(RunStageAtLevel(species, levels[species]), species);
    }
    EXPECT_EQ(RunStageAtLevel(SPECIES_VILEPLUME, 5), SPECIES_ODDISH);
    EXPECT_EQ(RunStageAtLevel(SPECIES_VILEPLUME, 31), SPECIES_GLOOM);
    EXPECT_EQ(RunStageAtLevel(SPECIES_NIDOKING, 16), SPECIES_NIDORINO);
}

TEST("Kanto run: early bosses use precursors and player stones still work")
{
    RUN.floor = 5;
    RUN.bosses[0] = BLAINE;
    RunGenerateEnemy();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), SPECIES_GROWLITHE);
    struct Pokemon mon;
    bool32 cancel = FALSE;
    CreateMon(&mon, SPECIES_GROWLITHE, 5, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, ITEM_FIRE_STONE, NULL, &cancel, CHECK_EVO), SPECIES_ARCANINE);
}

TEST("Kanto run: every species has a power curve and evolutions change the rating")
{
    for (u32 species = SPECIES_BULBASAUR; species <= SPECIES_MEW; species++)
        for (u32 level = 5; level <= 70; level += 5)
            EXPECT(RunSpeciesPower(species, level) > 0);
    EXPECT(RunSpeciesPower(SPECIES_PINSIR, 5) > 200);
    EXPECT(RunSpeciesPower(SPECIES_PINSIR, 10) < RunSpeciesPower(SPECIES_PINSIR, 5));
    EXPECT(RunSpeciesPower(SPECIES_PINSIR, 70) < 100);
    EXPECT(RunSpeciesPower(SPECIES_GROWLITHE, 5) > 100);
    EXPECT(RunSpeciesPower(SPECIES_GROWLITHE, 35) < 70);
    EXPECT(RunSpeciesPower(RunStageAtLevel(SPECIES_ARCANINE, 40), 40)
         > RunSpeciesPower(RunStageAtLevel(SPECIES_ARCANINE, 39), 39) * 2);
    EXPECT(RunSpeciesPower(RunStageAtLevel(SPECIES_DRAGONITE, 30), 30)
         > RunSpeciesPower(RunStageAtLevel(SPECIES_DRAGONITE, 29), 29));
    EXPECT(RunSpeciesPower(RunStageAtLevel(SPECIES_DRAGONITE, 55), 55)
         > RunSpeciesPower(RunStageAtLevel(SPECIES_DRAGONITE, 54), 54));
}

TEST("Kanto run: early Pinsir and Snorlax fight alone, weaker teams can add support")
{
    u32 floor = 0, seed = 0, lead = 0, count = 0;
    PARAMETRIZE { floor = 1; seed = 331; lead = SPECIES_PINSIR; count = 1; }
    PARAMETRIZE { floor = 5; seed = 1; lead = SPECIES_SNORLAX; count = 1; }
    PARAMETRIZE { floor = 47; seed = 53; lead = SPECIES_GROWLITHE; count = 4; }
    PARAMETRIZE { floor = 47; seed = 226; lead = SPECIES_GROWLITHE; count = 3; }
    RUN.floor = floor;
    RUN.seed = seed;
    RUN.bosses[0] = SLEEPER;
    RunGenerateEnemy();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), lead);
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], count);
}

TEST("Kanto run: common families can repeat while Hitmon pairs belong to Koichi")
{
    u32 floor = 94, seed = 0, id = 0;
    PARAMETRIZE { seed = 22; id = BUG_CATCHER; }
    PARAMETRIZE { seed = 23; id = BLACK_BELT; }
    PARAMETRIZE { seed = 108; id = BLACK_BELT; }
    PARAMETRIZE { seed = 172; id = BLACK_BELT; }
    PARAMETRIZE { floor = 95; id = KOICHI; }
    RUN.seed = seed;
    RUN.floor = floor;
    RUN.bosses[18] = KOICHI;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, id);
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    u32 hitmons = 0, beedrill = 0;
    for (u32 i = 0; i < count; i++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES);
        if (species == SPECIES_HITMONLEE || species == SPECIES_HITMONCHAN)
            hitmons++;
        if (species == SPECIES_BEEDRILL)
            beedrill++;
    }
    if (id == BUG_CATCHER)
        EXPECT(beedrill >= 2);
    else if (id == BLACK_BELT)
    {
        EXPECT(count >= 5);
        EXPECT_EQ(hitmons, 1);
    }
    else
    {
        EXPECT_EQ(hitmons, 2);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), SPECIES_HITMONLEE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_SPECIES), SPECIES_HITMONCHAN);
    }
}

TEST("Kanto run: rare additions are reachable on the intended trainers")
{
    static const struct {
        u8 seed, floor, trainer, species;
    } cases[] = {
        {0, 87, LASS, SPECIES_LICKITUNG},
        {2, 38, LASS, SPECIES_CHANSEY},
        {4, 71, SCIENTIST, SPECIES_ELECTABUZZ},
        {1, 70, SURGE, SPECIES_ELECTABUZZ},
        {0, 9, SCIENTIST, SPECIES_DITTO},
        {0, 9, SCIENTIST, SPECIES_PORYGON},
        {0, 73, COOLTRAINER, SPECIES_FLAREON},
        {1, 75, BLAINE, SPECIES_FLAREON},
        {1, 63, HIKER, SPECIES_OMANYTE},
        {5, 94, HIKER, SPECIES_OMASTAR},
        {1, 2, SWIMMER, SPECIES_OMANYTE},
        {0, 83, SWIMMER, SPECIES_OMASTAR},
        {2, 24, HIKER, SPECIES_KABUTO},
        {4, 77, HIKER, SPECIES_KABUTOPS},
        {0, 77, FISHERMAN, SPECIES_KABUTO},
        {1, 88, FISHERMAN, SPECIES_KABUTOPS},
    };
    u32 index = 0;
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
        PARAMETRIZE { index = i; }
    RUN.seed = cases[index].seed;
    RUN.floor = cases[index].floor;
    if (cases[index].trainer >= BROCK)
        RUN.bosses[RUN.floor / 5 - 1] = cases[index].trainer;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, cases[index].trainer);
    u32 matches = 0, eevees = 0;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        EXPECT_EQ(RunStageAtLevel(species, GetMonData(mon, MON_DATA_LEVEL)), species);
        EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
        matches += species == cases[index].species;
        eevees += RunStageAtLevel(species, 5) == SPECIES_EEVEE;
    }
    EXPECT_EQ(matches, 1);
    EXPECT(eevees <= 1);
}

TEST("Kanto run: offers, trainers and bosses use the same 1 in 512 shiny cutoff")
{
    // The first shiny roll uses 16 bits. These seeds yield 127 or 128,
    // immediately on either side of the 65536 / 512 cutoff.
    u32 seed = 0, floor = 1;
    bool32 player = FALSE, shiny = FALSE;
    PARAMETRIZE { player = TRUE; seed = 54140; shiny = TRUE; }
    PARAMETRIZE { player = TRUE; seed = 20651; }
    PARAMETRIZE { seed = 5705; shiny = TRUE; }
    PARAMETRIZE { seed = 8301; }
    PARAMETRIZE { floor = 100; seed = 10025; shiny = TRUE; }
    PARAMETRIZE { floor = 100; seed = 68599; }

    RUN.floor = floor;
    RUN.seed = seed;
    RUN.draft = player ? 0 : 3;
    if (player)
        RunGenerateOffers();
    else
        RunGenerateEnemy();
    struct Pokemon *mon = player ? &gRunOffers[0] : &gParties[B_TRAINER_OPPONENT_A][0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), shiny);
    if (shiny)
        for (u32 field = MON_DATA_HP_IV; field <= MON_DATA_SPDEF_IV; field++)
            EXPECT_EQ(GetMonData(mon, field), 31);
}

TEST("Kanto run: held reward bonuses include reserves and count each item once")
{
    RunStart();
    TEAM_SIZE = PARTY_SIZE;
    const u16 items[] = {ITEM_NONE, ITEM_AMULET_COIN, ITEM_EXP_SHARE, ITEM_MACHO_BRACE, ITEM_AMULET_COIN, ITEM_EXP_SHARE};
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        CreateMon(&TEAM[i], SPECIES_PIKACHU, 10, i, OTID_STRUCT_PLAYER_ID);
        SetMonData(&TEAM[i], MON_DATA_HELD_ITEM, &items[i]);
    }
    EXPECT_EQ(RunHeldBonuses(), RUN_AMULET_COIN | RUN_EXP_SHARE | RUN_MACHO_BRACE);
    gRunOpponent = HIKER;
    RUN.floor = 12;
    struct RunRewards rewards = RunCalculateRewards(RunHeldBonuses() | RUN_PAY_DAY);
    EXPECT_EQ(rewards.baseMoney, 320);
    EXPECT_EQ(rewards.moneyPercent, 30);
    EXPECT_EQ(rewards.money, 416);
    EXPECT_EQ(rewards.xpPercent, 10);
    EXPECT_EQ(rewards.baseXp, RunXP(13) - RunXP(12));
    EXPECT_EQ(rewards.xp, rewards.baseXp + rewards.baseXp / 10);
    EXPECT_EQ(rewards.evGain, 8);
    EXPECT_EQ(rewards.stat, STAT_DEF);
    RUN.evs[rewards.stat] += rewards.evGain;
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_DEF_EV), 8);
}

TEST("Kanto run: money bonuses add on top of boss pay and EV boosts respect both bank caps")
{
    RunStart();
    RUN.floor = 10;
    gRunOpponent = BROCK;
    struct RunRewards normal = RunCalculateRewards(0);
    EXPECT_EQ(normal.money, 600);
    EXPECT_EQ(normal.xp, normal.baseXp);
    EXPECT_EQ(normal.evGain, 8);
    EXPECT_EQ(RunCalculateRewards(RUN_AMULET_COIN).money, 690);
    EXPECT_EQ(RunCalculateRewards(RUN_PAY_DAY).money, 690);
    EXPECT_EQ(RunCalculateRewards(RUN_PAY_DAY | RUN_AMULET_COIN).money, 780);
    EXPECT_EQ(RunCalculateRewards(RUN_MACHO_BRACE).evGain, 16);
    RUN.evs[STAT_DEF] = 250;
    EXPECT_EQ(RunCalculateRewards(RUN_MACHO_BRACE).evGain, 5);
    RUN.evs[STAT_HP] = 255;
    RUN.evs[STAT_ATK] = 3;
    EXPECT_EQ(RunCalculateRewards(RUN_MACHO_BRACE).evGain, 2);
    RUN.evs[STAT_ATK] = 5;
    EXPECT_EQ(RunCalculateRewards(RUN_MACHO_BRACE).evGain, 0);
}

TEST("Kanto run: Lucky Egg is personal and adds to the shared EXP bonus")
{
    RunStart();
    RUN.floor = 50;
    gRunOpponent = ERIKA;
    TEAM_SIZE = 3;
    u16 item = ITEM_LUCKY_EGG;
    for (u32 i = 0; i < TEAM_SIZE; i++)
        CreateMon(&TEAM[i], SPECIES_PIKACHU, 20, i, OTID_STRUCT_PLAYER_ID);
    SetMonData(&TEAM[1], MON_DATA_HELD_ITEM, &item);
    u32 bonuses = RunHeldBonuses();
    struct RunRewards rewards = RunCalculateRewards(bonuses);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 0), rewards.baseXp);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 1), rewards.baseXp * 120 / 100);
    item = ITEM_EXP_SHARE;
    SetMonData(&TEAM[2], MON_DATA_HELD_ITEM, &item);
    bonuses = RunHeldBonuses();
    rewards = RunCalculateRewards(bonuses);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 0), rewards.baseXp * 110 / 100);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 1), rewards.baseXp * 130 / 100);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 2), rewards.baseXp * 110 / 100);
}

TEST("Kanto run: Pickup requires an empty slot and gives reproducible consumables")
{
    RunStart();
    TEAM_SIZE = 1;
    CreateMon(&TEAM[0], SPECIES_MEOWTH, 10, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(RunHeldBonuses() & RUN_PICKUP);
    u16 item = ITEM_ORAN_BERRY;
    SetMonData(&TEAM[0], MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(RunHeldBonuses() & RUN_PICKUP, 0);
    RUN.seed = 123;
    u32 finds = 0;
    for (u32 i = 1; i <= 100; i++)
    {
        RUN.floor = i;
        u32 found = RunPickupItem();
        EXPECT_EQ(RunPickupItem(), found);
        if (found == ITEM_NONE)
            continue;
        finds++;
        EXPECT(found == ITEM_SUPER_POTION || found == ITEM_HYPER_POTION || found == ITEM_FULL_HEAL
            || found == ITEM_REVIVE || found == ITEM_LUM_BERRY || found == ITEM_SITRUS_BERRY || found == ITEM_LEPPA_BERRY);
    }
    EXPECT(finds > 0 && finds < 25);
}

TEST("Kanto run: Trainer Tower blocks held item theft on both sides")
{
    u32 flags = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    EXPECT(!CanStealItem(0, 1, ITEM_ORAN_BERRY));
    EXPECT(!CanStealItem(1, 0, ITEM_LUCKY_EGG));
    gBattleTypeFlags = flags;
}

TEST("Kanto run: item rewards always offer two type boosts, one utility item and a separate Berry")
{
    u8 seen[(ITEMS_COUNT + 7) / 8] = {};
    u32 counts[3] = {};
    for (u32 seed = 0; seed < 128; seed++)
    {
        RUN.seed = seed;
        RUN.floor = 3 + 5 * (seed % 20);
        RunGenerateOffers();
        u16 offers[] = {gRunItems[0], gRunItems[1], gRunItems[2], gRunBerry};
        EXPECT(offers[0] != offers[1]);
        RunGenerateOffers();
        EXPECT_EQ(offers[3], gRunBerry);
        EXPECT_EQ(GetItemPocket(gRunBerry), POCKET_BERRIES);
        for (u32 i = 0; i < ARRAY_COUNT(offers); i++)
        {
            u32 item = offers[i];
            if (i < 3)
            {
                EXPECT_EQ(item, gRunItems[i]);
                EXPECT(GetItemPocket(item) != POCKET_BERRIES);
                EXPECT_EQ(GetItemHoldEffect(item) == HOLD_EFFECT_TYPE_POWER, i < 2);
            }
            if (!(seen[item / 8] & (1 << (item % 8))))
            {
                seen[item / 8] |= 1 << (item % 8);
                counts[i < 2 ? 0 : i - 1]++;
            }
        }
    }
    EXPECT_EQ(counts[0], 17);
    EXPECT_EQ(counts[1], 14);
    EXPECT_EQ(counts[2], 11);
}

TEST("Kanto run: setup follows the shuffled preview and battle music follows the actual opponent")
{
    static const u16 area[] = {
        [BROCK ... VIRIDIAN] = MUS_RG_GYM,
        [HIDEOUT] = MUS_RG_ROCKET_HIDEOUT, [SILPH] = MUS_RG_SILPH,
        [ANNE] = MUS_RG_SS_ANNE, [BLUE_SILPH] = MUS_RG_SILPH,
        [LORELEI] = MUS_RG_GYM, [BRUNO] = MUS_RG_ROCKET_HIDEOUT,
        [AGATHA] = MUS_RG_POKE_TOWER, [LANCE] = MUS_RG_VICTORY_ROAD,
        [KOICHI] = MUS_RG_PEWTER, [SLEEPER] = MUS_RG_ROUTE11,
        [GHOST_BOSS] = MUS_RG_POKE_TOWER,
        [ACE_M] = MUS_RG_GYM, [ACE_F] = MUS_RG_GYM,
        [BIRDS] = MUS_RG_VIRIDIAN_FOREST, [CHAMPION] = MUS_RG_VICTORY_ROAD,
        [FINAL_BOSS] = MUS_RG_ROCKET_HIDEOUT,
    };
    static const u16 battle[] = {
        [BROCK ... VIRIDIAN] = MUS_RG_VS_GYM_LEADER,
        [HIDEOUT ... BLUE_SILPH] = MUS_RG_VS_TRAINER,
        [LORELEI ... LANCE] = MUS_RG_VS_GYM_LEADER,
        [KOICHI] = MUS_RG_VS_TRAINER,
        [SLEEPER ... GHOST_BOSS] = MUS_RG_VS_WILD,
        [ACE_M ... ACE_F] = MUS_RG_VS_TRAINER,
        [BIRDS] = MUS_RG_VS_LEGEND, [CHAMPION] = MUS_RG_VS_CHAMPION,
        [FINAL_BOSS] = MUS_RG_VS_MEWTWO,
    };
    RunStart();
    for (u32 floor = 1; floor <= 100; floor++)
    {
        RUN.floor = floor;
        u32 boss = floor > 95 ? ACE_M + floor - 96 : RUN.bosses[(floor - 1) / 5];
        EXPECT_EQ(RunSetupMusic(), area[boss]);
        RunGenerateEnemy();
        EXPECT_EQ(RunBattleMusic(gRunOpponent), floor > 95 || floor % 5 == 0 ? battle[boss] : MUS_RG_VS_TRAINER);
    }
}

TEST("Kanto run: lab and Mart themes give way to the boss theme on the return warp")
{
    struct WarpData lab = {.mapGroup = MAP_GROUP(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB), .mapNum = MAP_NUM(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB)};
    struct WarpData mart = {.mapGroup = MAP_GROUP(MAP_CERULEAN_CITY_MART), .mapNum = MAP_NUM(MAP_CERULEAN_CITY_MART)};
    struct WarpData tower = {.mapGroup = MAP_GROUP(MAP_TRAINER_TOWER_1F), .mapNum = MAP_NUM(MAP_TRAINER_TOWER_1F)};
    RunStart();
    RUN.floor = 3;
    RUN.bosses[0] = ANNE;
    RUN.phase = RUN_RECRUIT;
    EXPECT_EQ(GetLocationMusic(&lab), MUS_RG_OAK_LAB);
    EXPECT_EQ(GetLocationMusic(&tower), MUS_RG_SS_ANNE);
    RUN.phase = RUN_MART;
    EXPECT_EQ(GetLocationMusic(&mart), MUS_POKE_MART);
    EXPECT_EQ(GetLocationMusic(&tower), MUS_RG_SS_ANNE);
}

TEST("Kanto run: replacing a partner returns exactly one held item to its pocket")
{
    u16 held = ITEM_NONE;
    PARAMETRIZE { held = ITEM_LEFTOVERS; }
    PARAMETRIZE { held = ITEM_LUM_BERRY; }
    SetBagItemsPointers();
    RunStart();
    TEAM_SIZE = PARTY_SIZE;
    CreateMon(&TEAM[3], SPECIES_PIKACHU, 20, 5, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gRunOffers[0], SPECIES_EEVEE, 20, 5, OTID_STRUCT_PLAYER_ID);
    SetMonData(&TEAM[3], MON_DATA_HELD_ITEM, &held);
    EXPECT(AddBagItem(held, 1));
    EXPECT(RunReplacePartner(3, &gRunOffers[0]));
    EXPECT_EQ(CountTotalItemQuantityInBag(held), 2);
    EXPECT_EQ(GetMonData(&TEAM[3], MON_DATA_SPECIES), SPECIES_EEVEE);
    EXPECT_EQ(GetMonData(&TEAM[3], MON_DATA_HELD_ITEM), ITEM_NONE);
}

TEST("Kanto run: a full bag leaves the outgoing partner and held item intact")
{
    SetBagItemsPointers();
    RunStart();
    TEAM_SIZE = PARTY_SIZE;
    u16 held = ITEM_LUCKY_EGG;
    CreateMon(&TEAM[2], SPECIES_PIKACHU, 20, 5, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gRunOffers[0], SPECIES_EEVEE, 20, 5, OTID_STRUCT_PLAYER_ID);
    SetMonData(&TEAM[2], MON_DATA_HELD_ITEM, &held);
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(held)];
    for (u32 i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_LEFTOVERS, 1);
    EXPECT(!RunReplacePartner(2, &gRunOffers[0]));
    EXPECT_EQ(GetMonData(&TEAM[2], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&TEAM[2], MON_DATA_HELD_ITEM), held);
    EXPECT_EQ(CountTotalItemQuantityInBag(held), 0);
}

TEST("Kanto run: two levels carry exact EXP progress across every Kanto growth curve")
{
    u32 species = SPECIES_NONE;
    PARAMETRIZE { species = SPECIES_PIKACHU; }
    PARAMETRIZE { species = SPECIES_BULBASAUR; }
    PARAMETRIZE { species = SPECIES_CLEFAIRY; }
    PARAMETRIZE { species = SPECIES_DRATINI; }
    const u32 *curve = gExperienceTables[gSpeciesInfo[species].growthRate];
    struct Pokemon mon;
    CreateMon(&mon, species, 5, 1, OTID_STRUCT_PLAYER_ID);
    for (u32 level = 5; level < MAX_LEVEL; level++)
    {
        u32 target = min(level + 2, MAX_LEVEL);
        SetMonData(&mon, MON_DATA_EXP, &curve[level]);
        CalculateMonStats(&mon);
        EXPECT_EQ(RunBoostTargetExp(&mon), curve[target]);

        // Even one point short of leveling, the reward must never grant a third level.
        u32 exp = curve[level + 1] - 1;
        SetMonData(&mon, MON_DATA_EXP, &exp);
        u32 boosted = RunBoostTargetExp(&mon);
        EXPECT_EQ(boosted, min(curve[target] + exp - curve[level], curve[MAX_LEVEL]));
        SetMonData(&mon, MON_DATA_EXP, &boosted);
        CalculateMonStats(&mon);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), target);
    }
}

static bool32 LevelMoveAt(u32 species, u32 level, u32 move)
{
    const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; list[i].move != LEVEL_UP_MOVE_END && list[i].level <= level; i++)
        if (list[i].move == move)
            return TRUE;
    return FALSE;
}

TEST("Kanto run: shuffled bosses learn legal attacks and scale their signature TMs by actual level")
{
    static const u8 unlock[] = {5, 15, 15, 20, 20, 25, 40, 35};
    u32 boss = BROCK;
    for (u32 i = BROCK; i <= GHOST_BOSS; i++)
        PARAMETRIZE { boss = i; }
    RUN.seed = 111 + boss;
    u32 signature = boss <= VIRIDIAN ? GetItemTMHMMoveId(gRunOpponents[boss].item) : MOVE_NONE;
    u32 signatures = 0, lateMachines = 0;
    for (u32 floor = 5; floor <= 95; floor += 5)
    {
        RUN.floor = floor;
        RUN.bosses[floor / 5 - 1] = boss;
        RunGenerateEnemy();
        for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            u32 level = GetMonData(mon, MON_DATA_LEVEL);
            u32 machines = 0;
            bool32 hasSignature = FALSE;
            for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + slot);
                if (move == MOVE_NONE)
                    continue;
                for (u32 j = 0; j < slot; j++)
                    EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + j));
                hasSignature |= move == signature;
                if (!LevelMoveAt(species, level, move))
                {
                    EXPECT(CanLearnTeachableMove(species, move));
                    machines++;
                    if (level < 15)
                        EXPECT(move == MOVE_ROCK_TOMB || move == MOVE_THIEF);
                    if (level < 30)
                        EXPECT(GetMovePower(move) <= 80);
                    if (level < 40)
                        EXPECT(GetMovePower(move) <= 100);
                    if (level >= 40 && move != signature)
                        lateMachines++;
                }
            }
            EXPECT(machines <= (level < 25 ? 1 : level < 40 ? 2 : 3));
            if (signature)
            {
                EXPECT_EQ(hasSignature, level >= unlock[boss - BROCK] && CanLearnTeachableMove(species, signature));
                signatures += hasSignature;
            }
        }
    }
    if (signature)
        EXPECT(signatures > 0);
    EXPECT(lateMachines > 0);
}

TEST("Kanto run: all five finale teams and Champion variants mix legal TM and natural moves")
{
    u32 variant = 0;
    for (u32 i = 0; i < 3; i++)
        PARAMETRIZE { variant = i; }
    static const u16 starters[] = {SPECIES_BLASTOISE, SPECIES_VENUSAUR, SPECIES_CHARIZARD};
    RUN.seed = variant;
    for (u32 floor = 96; floor <= 100; floor++)
    {
        RUN.floor = floor;
        RunGenerateEnemy();
        for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            u32 level = GetMonData(mon, MON_DATA_LEVEL);
            if (floor == 99 && i == 5)
                EXPECT_EQ(species, starters[variant]);
            if (species == SPECIES_EXEGGUTOR)
            {
                EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_PSYCHIC);
                EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_GIGA_DRAIN);
            }
            u32 natural = 0, attacks = 0;
            for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + slot);
                EXPECT(move != MOVE_NONE);
                for (u32 j = 0; j < slot; j++)
                    EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + j));
                if (LevelMoveAt(species, level, move))
                    natural++;
                else
                    EXPECT(CanLearnTeachableMove(species, move));
                if (GetMovePower(move))
                {
                    attacks++;
                    if (species == SPECIES_EXEGGUTOR || species == SPECIES_GENGAR || species == SPECIES_ALAKAZAM || species == SPECIES_MEWTWO)
                        EXPECT_EQ(GetBattleMoveCategory(move), DAMAGE_CATEGORY_SPECIAL);
                }
            }
            EXPECT(attacks >= 2);
            EXPECT(natural > 0 && natural < MAX_MON_MOVES);
        }
    }
}
