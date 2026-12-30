#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "battle_gimmick.h"
#include "battle_util.h"
#include "data.h"
#include "item.h"
#include "move.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/maps.h"
#include "run.h"
#include "m4a.h"
#include "main.h"
#include "sound.h"
#include "task.h"
#include "test/test.h"
#include "text.h"
#include "constants/items.h"
#include "constants/songs.h"

TEST("Kanto run: ability names fit beside the recruit portrait")
{
    for (u32 species = 1; species <= SPECIES_MEW; species++)
    {
        for (u32 slot = 0; slot < 2; slot++)
        {
            const u8 *name = gAbilitiesInfo[GetAbilityBySpecies(species, slot)].name;
            EXPECT(GetStringWidth(GetFontIdToFit(name, FONT_NORMAL, 0, 94), name, 0) <= 94);
        }
    }
    for (u32 id = 1; id < SPECIAL_KANTO_END; id++)
    {
        const u8 *name = gAbilitiesInfo[GetAbilityBySpecies(gRunSpecials[id].species, 0)].name;
        EXPECT(GetStringWidth(GetFontIdToFit(name, FONT_NORMAL, 0, 94), name, 0) <= 94);
    }
}

TEST("Kanto run: reference curve and shuffled boss schedule")
{
    RunShuffle();
    u32 seen = 0, xp = 0;
    for (u32 f = 1; f < RUN_END; f++)
    {
        EXPECT(RunXP(f + 1) > RunXP(f));
        xp += RunXP(f + 1) - RunXP(f);
        if (f < RUN_GAUNTLET && f % 3 == 0)
        {
            EXPECT_EQ(RunBoss(f - 2), RunBoss(f));
            u32 id = RunBoss(f);
            EXPECT(id >= BROCK && id <= GHOST_BOSS && id != SILPH);
            if (id == HIDEOUT) id = VIRIDIAN;
            if (id == BLUE_SILPH) id = ANNE;
            EXPECT(!(seen & (1u << id)));
            seen |= 1u << id;
        }
    }
    EXPECT_EQ(__builtin_popcount(seen), 8);
    EXPECT_EQ(RunBoss(25), PROF_OAK);
    EXPECT_EQ(RunBoss(26), ACE_M);
    EXPECT_EQ(RunBoss(27), ACE_F);
    EXPECT_EQ(RunBoss(28), BIRDS);
    EXPECT_EQ(RunBoss(29), CHAMPION);
    EXPECT_EQ(RunBoss(30), FINAL_BOSS);
    EXPECT_EQ(xp, 342875);
    EXPECT_EQ(RunLevel(1), 5);
    EXPECT_EQ(RunLevel(24), 59);
    EXPECT_EQ(RunLevel(30), 70);
}

TEST("Kanto run: Gen 3 rules and unavailable player gimmicks")
{
    RunStartRegion(RUN_REGION_KANTO);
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
    for (u32 i = 1; i <= 30; i++) PARAMETRIZE { floor = i; }
    RunShuffle();
    for (u32 i = 0; i < PARTY_SIZE; i++)
        RUN.oakTeam[i].species = SPECIES_BULBASAUR;
    RUN.floor = floor;
    RunGenerateEnemy();
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count >= 1 && count <= 6);
    if (floor >= 25)
    {
        const u8 counts[] = {6, 5, 5, 3, 6, 1};
        EXPECT_EQ(count, counts[floor - 25]);
    }
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        u32 held = GetMonData(mon, MON_DATA_HELD_ITEM);
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT_EQ(gRunOpponent >= BROCK ? RunBossStageAtLevel(species, level) : RunStageAtLevel(species, level), species);
        EXPECT(species >= 1 && species < SPECIES_MEW);
        EXPECT_EQ(species == SPECIES_MEWTWO, floor == 30);
        EXPECT_EQ(species >= SPECIES_ARTICUNO && species <= SPECIES_MOLTRES, floor == 28);
        EXPECT_EQ(GetMonData(mon, MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
        EXPECT_EQ(GetMonData(mon, MON_DATA_TERA_TYPE), TYPE_MYSTERY);
        if (gRunOpponent == SLEEPER)
            EXPECT_EQ(held, ITEM_LEFTOVERS);
        else if (gRunOpponent == GHOST_BOSS && !i)
            EXPECT_EQ(held, ITEM_THICK_CLUB);
        else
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
    RUN.floor = 1 + seed % 24;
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
    EXPECT_EQ(gRunOpponents[MISTY].item, ITEM_HM03);
    EXPECT_EQ(gRunOpponents[SURGE].item, ITEM_TM24);
    EXPECT_EQ(gRunOpponents[SABRINA].item, ITEM_TM29);
    EXPECT_EQ(gRunOpponents[LORELEI].item, ITEM_TM13);
    EXPECT_EQ(gRunOpponents[ANNE].item, ITEM_FULL_RESTORE);
    EXPECT_EQ(gRunOpponents[BLUE_SILPH].item, ITEM_FULL_RESTORE);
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
        PARAMETRIZE { id = i; floor = 3; }
        PARAMETRIZE { id = i; floor = 24; }
    }
    RUN.seed = 300 + id;
    RUN.floor = floor;
    RUN.bosses[floor / 3 - 1] = id;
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
        if (id == GHOST_BOSS && floor == 3)
            EXPECT(species == SPECIES_CUBONE || species == SPECIES_GASTLY);
    }
}

TEST("Kanto run: boss stone and trade evolution thresholds are independent of ordinary offers")
{
    static const u8 levels[SPECIES_MEW + 1] =
    {
        [SPECIES_WIGGLYTUFF] = 18,
        [SPECIES_RAICHU] = 22, [SPECIES_CLEFABLE] = 22,
        [SPECIES_NIDOQUEEN] = 25, [SPECIES_NIDOKING] = 25, [SPECIES_VILEPLUME] = 25,
        [SPECIES_POLIWRATH] = 25, [SPECIES_VICTREEBEL] = 25,
        [SPECIES_NINETALES] = 25, [SPECIES_FLAREON] = 25,
        [SPECIES_VAPOREON] = 28, [SPECIES_JOLTEON] = 28, [SPECIES_STARMIE] = 28,
        [SPECIES_CLOYSTER] = 30, [SPECIES_EXEGGUTOR] = 30, [SPECIES_ARCANINE] = 30,
        [SPECIES_ALAKAZAM] = 25, [SPECIES_GOLEM] = 28, [SPECIES_GENGAR] = 30, [SPECIES_MACHAMP] = 30,
    };
    for (u32 species = 1; species <= SPECIES_MEW; species++)
    {
        if (!levels[species])
            continue;
        EXPECT(RunBossStageAtLevel(species, levels[species] - 1) != species);
        EXPECT_EQ(RunBossStageAtLevel(species, levels[species]), species);
    }
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_STARMIE, 34), SPECIES_STARMIE);
    EXPECT_EQ(RunStageAtLevel(SPECIES_STARMIE, 34), SPECIES_STARYU);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_ALAKAZAM, 15), SPECIES_ABRA);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_ALAKAZAM, 19), SPECIES_KADABRA);
    EXPECT_EQ(RunStageAtLevel(SPECIES_ALAKAZAM, 19), SPECIES_KADABRA);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_GENGAR, 25), SPECIES_HAUNTER);
    EXPECT_EQ(RunStageAtLevel(SPECIES_GENGAR, 25), SPECIES_HAUNTER);
}

TEST("Kanto run: Misty fights with and offers Starmie in the fourth stage")
{
    RUN.floor = 12;
    RUN.bosses[3] = MISTY;
    RunGenerateEnemy();
    struct Pokemon *ace = &gParties[B_TRAINER_OPPONENT_A][0];
    EXPECT_EQ(GetMonData(ace, MON_DATA_LEVEL), 33);
    EXPECT_EQ(GetMonData(ace, MON_DATA_SPECIES), SPECIES_STARMIE);
    RUN.floor++;
    RUN.phase = RUN_RECRUIT;
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_SPECIES), SPECIES_STARMIE);
    EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_PERSONALITY), GetMonData(ace, MON_DATA_PERSONALITY));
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
    RUN.floor = 3;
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

TEST("Kanto run: early Pinsir can fight alone but boss Snorlax has a partner")
{
    u32 floor = 0, seed = 0, lead = 0, count = 0;
    PARAMETRIZE { floor = 1; seed = 331; lead = SPECIES_PINSIR; count = 1; }
    PARAMETRIZE { floor = 3; seed = 1; lead = SPECIES_SNORLAX; count = 2; }
    PARAMETRIZE { floor = 13; seed = 3377521259; lead = SPECIES_GROWLITHE; count = 4; }
    PARAMETRIZE { floor = 11; seed = 3576199150; lead = SPECIES_GROWLITHE; count = 3; }
    RUN.floor = floor;
    RUN.seed = seed;
    RUN.bosses[0] = SLEEPER;
    RunGenerateEnemy();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), lead);
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], count);
}

TEST("Kanto run: common families can repeat while Hitmon pairs belong to Koichi")
{
    u32 floor = 23, seed = 0, id = 0;
    PARAMETRIZE { seed = 610608067; id = BUG_CATCHER; }
    PARAMETRIZE { seed = 610608068; id = BLACK_BELT; }
    PARAMETRIZE { seed = 610608153; id = BLACK_BELT; }
    PARAMETRIZE { seed = 610608217; id = BLACK_BELT; }
    PARAMETRIZE { floor = 24; id = KOICHI; }
    RUN.seed = seed;
    RUN.floor = floor;
    RUN.bosses[7] = KOICHI;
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
        u32 seed;
        u8 floor, trainer, species;
    } cases[] = {
        {345, 23, LASS, SPECIES_LICKITUNG},
        {579, 23, LASS, SPECIES_CHANSEY},
        {20, 23, SCIENTIST, SPECIES_ELECTABUZZ},
        {870653373, 18, SURGE, SPECIES_ELECTABUZZ},
        {825, 23, SCIENTIST, SPECIES_DITTO},
        {496, 23, SCIENTIST, SPECIES_PORYGON},
        {1244, 23, COOLTRAINER, SPECIES_FLAREON},
        {1069331091, 21, BLAINE, SPECIES_FLAREON},
        {599, 11, HIKER, SPECIES_OMANYTE},
        {156, 23, HIKER, SPECIES_OMASTAR},
        {837, 11, SWIMMER, SPECIES_OMANYTE},
        {777, 23, SWIMMER, SPECIES_OMASTAR},
        {211, 11, HIKER, SPECIES_KABUTO},
        {512, 23, HIKER, SPECIES_KABUTOPS},
        {63, 11, FISHERMAN, SPECIES_KABUTO},
        {2875, 23, FISHERMAN, SPECIES_KABUTOPS},
    };
    u32 index = 0;
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
        PARAMETRIZE { index = i; }
    RUN.seed = cases[index].seed;
    RUN.floor = cases[index].floor;
    if (cases[index].trainer >= BROCK)
        RUN.bosses[RUN.floor / 3 - 1] = cases[index].trainer;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, cases[index].trainer);
    u32 matches = 0, eevees = 0;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT_EQ(gRunOpponent >= BROCK ? RunBossStageAtLevel(species, level) : RunStageAtLevel(species, level), species);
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
    PARAMETRIZE { floor = 30; seed = 2658762859; shiny = TRUE; }
    PARAMETRIZE { floor = 30; seed = 2658821433; }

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

TEST("Kanto run: held reward bonuses stack additively across the whole party")
{
    RunStartRegion(RUN_REGION_KANTO);
    TEAM_SIZE = PARTY_SIZE;
    const u16 items[] = {ITEM_NONE, ITEM_AMULET_COIN, ITEM_EXP_SHARE, ITEM_MACHO_BRACE, ITEM_AMULET_COIN, ITEM_EXP_SHARE};
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        CreateMon(&TEAM[i], SPECIES_PIKACHU, 10, i, OTID_STRUCT_PLAYER_ID);
        SetMonData(&TEAM[i], MON_DATA_HELD_ITEM, &items[i]);
    }
    struct RunBonuses bonuses = RunHeldBonuses();
    bonuses.payDayMultiplier = 1;
    gRunOpponent = HIKER;
    RUN.floor = 12;
    struct RunRewards rewards = RunCalculateRewards(bonuses);
    EXPECT_EQ(rewards.baseMoney, 1440);
    EXPECT_EQ(rewards.moneyPercent, 45);
    EXPECT_EQ(rewards.money, 2088);
    EXPECT_EQ(rewards.xpPercent, 20);
    EXPECT_EQ(rewards.baseXp, RunXP(13) - RunXP(12));
    EXPECT_EQ(rewards.xp, rewards.baseXp * 120 / 100);
    EXPECT_EQ(rewards.evGain, 28);
    EXPECT_EQ(rewards.stat, STAT_DEF);
    RUN.evs[rewards.stat] += rewards.evGain;
    RunGenerateOffers();
    EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_DEF_EV), 28);
}

TEST("Kanto run: each additional holder adds the same base bonus up to six copies")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 10;
    gRunOpponent = BROCK;
    const u16 items[] = {ITEM_EXP_SHARE, ITEM_AMULET_COIN, ITEM_MACHO_BRACE};
    for (u32 i = 0; i < PARTY_SIZE; i++)
        CreateMon(&TEAM[i], SPECIES_PIKACHU, 20, i, OTID_STRUCT_PLAYER_ID);
    for (u32 item = 0; item < ARRAY_COUNT(items); item++)
    {
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            TEAM_SIZE = i + 1;
            SetMonData(&TEAM[i], MON_DATA_HELD_ITEM, &items[item]);
            struct RunBonuses bonuses = RunHeldBonuses();
            bonuses.payDayMultiplier = 1;
            struct RunRewards r = RunCalculateRewards(bonuses);
            EXPECT_EQ(r.xpPercent, items[item] == ITEM_EXP_SHARE ? 10 * TEAM_SIZE : 0);
            EXPECT_EQ(r.moneyPercent, 15 + (items[item] == ITEM_AMULET_COIN ? 15 * TEAM_SIZE : 0));
            EXPECT_EQ(r.evGain, items[item] == ITEM_MACHO_BRACE ? 20 * (1 + TEAM_SIZE) : 20);
        }
    }
}

TEST("Kanto run: money bonuses add on top of boss pay and EV boosts respect both bank caps")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 10;
    gRunOpponent = BROCK;
    struct RunRewards normal = RunCalculateRewards((struct RunBonuses){});
    EXPECT_EQ(normal.money, 2600);
    EXPECT_EQ(normal.xp, normal.baseXp);
    EXPECT_EQ(normal.evGain, 20);
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.amuletCoins = 1}).money, 2990);
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.payDayMultiplier = 1}).money, 2990);
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.payDayMultiplier = 1, .amuletCoins = 1}).money, 3380);
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.machoBraces = 1}).evGain, 40);
    RUN.evs[STAT_DEF] = 250;
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.machoBraces = 1}).evGain, 5);
    RUN.evs[STAT_HP] = 255;
    RUN.evs[STAT_ATK] = 3;
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.machoBraces = 1}).evGain, 2);
    RUN.evs[STAT_ATK] = 5;
    EXPECT_EQ(RunCalculateRewards((struct RunBonuses){.machoBraces = 1}).evGain, 0);
}

TEST("Kanto run: Mewtwo awards the Master Ball without postgame training")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = RUN_END;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, FINAL_BOSS);
    EXPECT_EQ(gRunOpponents[gRunOpponent].item, ITEM_MASTER_BALL);
    struct RunBonuses bonuses = {.expShares = 3, .luckyEggMask = 1, .machoBraces = 2};
    struct RunRewards rewards = RunCalculateRewards(bonuses);
    EXPECT_EQ(rewards.baseXp, 0);
    EXPECT_EQ(rewards.xp, 0);
    EXPECT_EQ(RunSlotXp(&rewards, bonuses, 0), 0);
    EXPECT_EQ(rewards.evGain, 0);
    RUN.floor--;
    RunGenerateEnemy();
    rewards = RunCalculateRewards(bonuses);
    EXPECT(rewards.xp > 0);
    EXPECT(rewards.evGain > 0);
}

TEST("Kanto run: Lucky Egg is personal and adds to the shared EXP bonus")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 15;
    gRunOpponent = ERIKA;
    TEAM_SIZE = 3;
    u16 item = ITEM_LUCKY_EGG;
    for (u32 i = 0; i < TEAM_SIZE; i++)
        CreateMon(&TEAM[i], SPECIES_PIKACHU, 20, i, OTID_STRUCT_PLAYER_ID);
    SetMonData(&TEAM[1], MON_DATA_HELD_ITEM, &item);
    struct RunBonuses bonuses = RunHeldBonuses();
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
    RunStartRegion(RUN_REGION_KANTO);
    TEAM_SIZE = 1;
    CreateMon(&TEAM[0], SPECIES_MEOWTH, 10, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(RunHeldBonuses().pickup);
    u16 item = ITEM_ORAN_BERRY;
    SetMonData(&TEAM[0], MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(RunHeldBonuses().pickup, 0);
    RUN.seed = 123;
    u32 finds = 0;
    for (u32 i = 1; i <= 30; i++)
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

TEST("Kanto run: item rewards always offer a type boost, a utility item, a wildcard and a separate Berry")
{
    u8 seen[ITEMS_COUNT] = {};
    u32 counts[4] = {};
    for (u32 seed = 0; seed < 256; seed++)
    {
        RUN.seed = seed;
        RUN.floor = 3 + 3 * (seed % 8);
        RunGenerateOffers();
        u16 offers[] = {gRunItems[0], gRunItems[1], gRunItems[2], gRunBerry};
        EXPECT(offers[0] != offers[1]);
        EXPECT(offers[2] != offers[0] && offers[2] != offers[1]);
        RunGenerateOffers();
        EXPECT_EQ(offers[3], gRunBerry);
        EXPECT_EQ(GetItemPocket(gRunBerry), POCKET_BERRIES);
        for (u32 i = 0; i < ARRAY_COUNT(offers); i++)
        {
            u32 item = offers[i];
            if (i < 3)
            {
                EXPECT_EQ(item, gRunItems[i]);
                EXPECT(item != ITEM_LEFTOVERS);
                EXPECT(GetItemPocket(item) != POCKET_BERRIES);
                if (i < 2)
                    EXPECT_EQ(GetItemHoldEffect(item) == HOLD_EFFECT_TYPE_POWER, i == 0);
            }
            if (!(seen[item] & (1 << i)))
            {
                seen[item] |= 1 << i;
                counts[i]++;
            }
        }
    }
    EXPECT_EQ(counts[0], 17);
    EXPECT_EQ(counts[1], 13);
    EXPECT_EQ(counts[2], 30);
    EXPECT_EQ(counts[3], 11);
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
        [PROF_OAK] = MUS_RG_PALLET,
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
        [PROF_OAK ... ACE_F] = MUS_RG_VS_TRAINER,
        [BIRDS] = MUS_RG_VS_LEGEND, [CHAMPION] = MUS_RG_VS_CHAMPION,
        [FINAL_BOSS] = MUS_RG_VS_MEWTWO,
    };
    RunStartRegion(RUN_REGION_KANTO);
    for (u32 i = 0; i < PARTY_SIZE; i++)
        RUN.oakTeam[i].species = SPECIES_CHARMANDER;
    for (u32 floor = 1; floor <= 30; floor++)
    {
        RUN.floor = floor;
        u32 boss = floor >= 25 ? PROF_OAK + floor - 25 : RUN.bosses[(floor - 1) / 3];
        EXPECT_EQ(RunSetupMusic(), area[boss]);
        RunGenerateEnemy();
        EXPECT_EQ(RunBattleMusic(gRunOpponent), floor >= 25 || floor % 3 == 0 ? battle[boss] : MUS_RG_VS_TRAINER);
    }
}

TEST("Kanto run: setup music follows each boss only during preparation")
{
    RunStartRegion(RUN_REGION_KANTO);
    EXPECT_EQ(RunMenuMusic(), MUS_NONE);
    RUN.phase = RUN_PREP;
    RunContinue();
    for (u32 boss = BROCK; boss <= GHOST_BOSS; boss++)
    {
        RUN.bosses[0] = boss;
        EXPECT_EQ(RunMenuMusic(), RunSetupMusic());
    }
    RUN.phase = RUN_REWARD;
    RunContinue();
    for (u32 floor = RUN_GAUNTLET; floor <= RUN_END; floor++)
    {
        RUN.floor = floor;
        EXPECT_EQ(RunMenuMusic(), RunSetupMusic());
    }
    RUN.phase = RUN_READY;
    RunContinue();
    EXPECT_EQ(RunMenuMusic(), MUS_NONE);
    RUN.phase = RUN_WILD;
    RunContinue();
    EXPECT_EQ(RunMenuMusic(), MUS_NONE);
}

TEST("Regional field: legacy Tower saves redirect to the opening lab or active boss stage")
{
    u32 region, lab;
    PARAMETRIZE { region = RUN_REGION_KANTO; lab = MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB; }
    PARAMETRIZE { region = RUN_REGION_JOHTO; lab = MAP_NEW_BARK_TOWN_LAB; }
    EXPECT(RunStartRegion(region));
    RUN.phase = RUN_READY;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_TRAINER_TOWER_1F);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_TRAINER_TOWER_1F);
    EXPECT(RunRedirectCheckpoint());
    EXPECT(GetDestinationWarpMapHeader() == Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(lab), MAP_NUM(lab)));
    RUN.floor = 2;
    RUN.phase = RUN_PREP;
    EXPECT(RunRedirectCheckpoint());
    EXPECT(GetDestinationWarpMapHeader() == Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_RUN_STAGE), MAP_NUM(MAP_RUN_STAGE)));
    EXPECT_EQ(GetWarpDestinationMusic(), RunSetupMusic());
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_RUN_STAGE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_RUN_STAGE);
    EXPECT(!RunRedirectCheckpoint());
}

TEST("Regional menu: clearing the active slot removes party, items and milestones across Continue")
{
    u32 region = RUN_REGION_KANTO;
    PARAMETRIZE { region = RUN_REGION_KANTO; }
    PARAMETRIZE { region = RUN_REGION_JOHTO; }
    EXPECT(RunStartRegion(region));
    RUN.phase = RUN_PREP;
    RUN.floor = 6;
    RunAwardMilestone(5);
    RunGenerateOffers();
    TEAM[0] = gRunOffers[0];
    TEAM_SIZE = 1;
    EXPECT(AddBagItem(ITEM_RARE_CANDY, 1));
    RunChooseRegion();
    RunContinue();
    EXPECT(!RunCanContinue());
    EXPECT_EQ(RUN.floor, 0);
    EXPECT_EQ(TEAM_SIZE, 0);
    EXPECT(!CheckBagHasItem(ITEM_RARE_CANDY, 1));
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_ATTACK));
    EXPECT_EQ(RunMenuMusic(), MUS_NONE);
}

TEST("Regional music: setup loops on completion and resumes only after a submenu releases audio")
{
    u32 region = RUN_REGION_KANTO;
    PARAMETRIZE { region = RUN_REGION_KANTO; }
    PARAMETRIZE { region = RUN_REGION_JOHTO; }
    EXPECT(RunStartRegion(region));
    RUN.phase = RUN_PREP;
    RunContinue();
    u16 theme = RunSetupMusic();
    MainCallback callback = gMain.callback2;
    InitMapMusic();
    PlayNewMapMusic(theme);
    MapMusicMain();
    EXPECT(gMPlayInfo_BGM.songHeader == gSongTable[theme].header);

    // Simulate the summary screen ducking music for a cry at the loop boundary.
    gMain.callback2 = CB2_PartyMenuFromStartMenu;
    gMPlayInfo_BGM.clock = 123;
    gMPlayInfo_BGM.status = MUSICPLAYER_STATUS_PAUSE;
    u8 cry = CreateTask(Task_DuckBGMForPokemonCry, 80);
    MapMusicMain();
    EXPECT_EQ(gMPlayInfo_BGM.clock, 123);
    DestroyTask(cry);
    gMPlayInfo_SE1.status = 1;
    MapMusicMain();
    EXPECT_EQ(gMPlayInfo_BGM.clock, 123);
    gMPlayInfo_SE1.status = gMPlayInfo_SE2.status = gMPlayInfo_SE3.status = MUSICPLAYER_STATUS_PAUSE;
    MapMusicMain();
    EXPECT_EQ(gMPlayInfo_BGM.clock, 0);

    gMPlayInfo_BGM.clock = 456;
    gMPlayInfo_BGM.status = MUSICPLAYER_STATUS_PAUSE | 1;
    MapMusicMain();
    EXPECT(!IsBGMPlaying());
    gMain.callback2 = CB2_Overworld;
    MapMusicMain();
    EXPECT(IsBGMPlaying());
    EXPECT_EQ(gMPlayInfo_BGM.clock, 456);

    gMain.callback2 = CB2_PartyMenuFromStartMenu;
    PlayNewMapMusic(MUS_EVOLUTION);
    MapMusicMain();
    gMPlayInfo_BGM.status = 1;
    MapMusicMain();
    EXPECT_EQ(GetCurrentMapMusic(), MUS_EVOLUTION);
    gMPlayInfo_BGM.status = MUSICPLAYER_STATUS_PAUSE;
    MapMusicMain();
    EXPECT_EQ(GetCurrentMapMusic(), MUS_EVOLUTION);
    gMain.callback2 = CB2_Overworld;
    MapMusicMain();
    EXPECT_EQ(GetCurrentMapMusic(), theme);
    EXPECT(gMPlayInfo_BGM.songHeader == gSongTable[theme].header);
    // A shop warp owns its transition. Recovery must not replace the shop music.
    PlayNewMapMusic(MUS_POKE_MART);
    MapMusicMain();
    gMPlayInfo_BGM.status = 1;
    MapMusicMain();
    EXPECT_EQ(GetCurrentMapMusic(), MUS_POKE_MART);
    FadeOutAndPlayNewMapMusic(theme, 4);
    gMPlayInfo_BGM.status = MUSICPLAYER_STATUS_PAUSE;
    MapMusicMain();
    EXPECT(gMPlayInfo_BGM.songHeader == gSongTable[theme].header);

    // A fanfare can pause the theme even with the overworld callback active.
    gMPlayInfo_BGM.status = 1;
    PlayFanfare(MUS_LEVEL_UP);
    MapMusicMain();
    EXPECT(!IsBGMPlaying());
    for (u32 i = 0; i < 100 && !IsFanfareTaskInactive(); i++)
        RunTasks();
    EXPECT(IsFanfareTaskInactive());
    MapMusicMain();
    EXPECT(IsBGMPlaying());
    gMain.callback2 = callback;
    ResetMapMusic();
}

TEST("Kanto run: lab and Mart themes give way to the boss theme on the return warp")
{
    struct WarpData lab = {.mapGroup = MAP_GROUP(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB), .mapNum = MAP_NUM(MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB)};
    struct WarpData mart = {.mapGroup = MAP_GROUP(MAP_CERULEAN_CITY_MART), .mapNum = MAP_NUM(MAP_CERULEAN_CITY_MART)};
    struct WarpData stage = {.mapGroup = MAP_GROUP(MAP_RUN_STAGE), .mapNum = MAP_NUM(MAP_RUN_STAGE)};
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 3;
    RUN.bosses[0] = ANNE;
    RUN.phase = RUN_RECRUIT;
    EXPECT_EQ(GetLocationMusic(&lab), MUS_RG_OAK_LAB);
    EXPECT_EQ(GetLocationMusic(&stage), MUS_RG_SS_ANNE);
    RUN.phase = RUN_MART;
    EXPECT_EQ(GetLocationMusic(&mart), MUS_POKE_MART);
    EXPECT_EQ(GetLocationMusic(&stage), MUS_RG_SS_ANNE);
}

TEST("Kanto run: replacing a partner returns exactly one held item to its pocket")
{
    u16 held = ITEM_NONE;
    PARAMETRIZE { held = ITEM_LEFTOVERS; }
    PARAMETRIZE { held = ITEM_LUM_BERRY; }
    SetBagItemsPointers();
    RunStartRegion(RUN_REGION_KANTO);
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
    RunStartRegion(RUN_REGION_KANTO);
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

static bool32 TutorOffers(const struct RunTutorList *list, u32 move)
{
    for (u32 i = 0; i < list->count; i++)
        if (list->moves[i] == move)
            return TRUE;
    return FALSE;
}

TEST("Kanto run: tutor includes FireRed tutors, eggs and level-eligible pre-evolution moves")
{
    struct RunTutorList list;
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_CHARIZARD, 36, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(TutorOffers(&list, MOVE_BLAST_BURN));
    EXPECT(TutorOffers(&list, MOVE_DRAGON_DANCE));
    EXPECT(!TutorOffers(&list, MOVE_FIRE_BLAST)); // TM only
    EXPECT(!TutorOffers(&list, MOVE_FIRE_SPIN)); // Too early even as Charmander.
    EXPECT(!TutorOffers(&list, MOVE_HYDRO_CANNON));
    CreateMon(&mon, SPECIES_ARCANINE, 30, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(TutorOffers(&list, MOVE_TAKE_DOWN));
    EXPECT(!TutorOffers(&list, MOVE_FLAME_WHEEL));
    CreateMon(&mon, SPECIES_ARCANINE, 31, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(TutorOffers(&list, MOVE_FLAME_WHEEL));
    CreateMon(&mon, SPECIES_DITTO, 50, 1, OTID_STRUCT_PLAYER_ID);
    SetMonMoveSlot(&mon, MOVE_TRANSFORM, 0);
    RunTutorMoves(&mon, &list);
    EXPECT_EQ(list.count, 0);
}

TEST("Kanto run: tutoring preserves special moves and keeps unrelated forms separate")
{
    struct RunTutorList list;
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_RAICHU_PUKA, 40, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(TutorOffers(&list, MOVE_SURF));
    EXPECT(TutorOffers(&list, MOVE_SWEET_KISS));
    CreateMon(&mon, SPECIES_RAICHU_ASH, 40, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(!TutorOffers(&list, MOVE_SURF));
    CreateMon(&mon, SPECIES_GYARADOS_GOLD, 20, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(TutorOffers(&list, MOVE_DRAGON_DANCE));
    CreateMon(&mon, SPECIES_JOLTEON, 45, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&mon, &list);
    EXPECT(!TutorOffers(&list, MOVE_WATER_GUN));
}

TEST("Kanto run: tutor lists fit, exclude known moves and have no duplicates")
{
    u32 species = SPECIES_NONE;
    for (u32 i = 1; i <= SPECIES_MEW; i++)
        PARAMETRIZE { species = i; }
    for (u32 i = SPECIES_PIKACHU_ASH; i <= SPECIES_MISSINGNO; i++)
        PARAMETRIZE { species = i; }
    struct Pokemon mon;
    struct RunTutorList list;
    CreateMon(&mon, species, MAX_LEVEL, 1, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&mon);
    RunTutorMoves(&mon, &list);
    EXPECT(list.count < RUN_TUTOR_CAPACITY);
    for (u32 i = 0; i < list.count; i++)
        EXPECT(!MonKnowsMove(&mon, list.moves[i]));
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&mon, MOVE_NONE, i);
    RunTutorMoves(&mon, &list);
    EXPECT(list.count < RUN_TUTOR_CAPACITY);
    for (u32 i = 0; i < list.count; i++)
    {
        EXPECT(list.moves[i] > MOVE_NONE && list.moves[i] < MOVES_COUNT_GEN3);
        for (u32 j = 0; j < i; j++)
            EXPECT(list.moves[i] != list.moves[j]);
    }
}

TEST("Kanto run: a tutor lesson can replace an HM except Puka's signature Surf")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.phase = RUN_TUTOR;
    TEAM_SIZE = 2;
    CreateMon(&TEAM[0], SPECIES_PIKACHU_PUKA, 24, 1, OTID_STRUCT_PLAYER_ID);
    CreateMon(&TEAM[1], SPECIES_BULBASAUR, 24, 1, OTID_STRUCT_PLAYER_ID);
    SetMonMoveSlot(&TEAM[0], MOVE_SURF, 0);
    SetMonMoveSlot(&TEAM[1], MOVE_CUT, 0);
    EXPECT(!RunTeachMove(0, MOVE_THUNDERBOLT, 0));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_MOVE1), MOVE_SURF);
    EXPECT_EQ(RUN.phase, RUN_TUTOR);
    EXPECT(RunTeachMove(1, MOVE_PETAL_DANCE, 0));
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_MOVE1), MOVE_PETAL_DANCE);
    EXPECT_EQ(RUN.phase, RUN_TUTORED);
}

TEST("Kanto run: a lesson belongs to the visit and can be used on the same partner next time")
{
    RunStartRegion(RUN_REGION_KANTO);
    TEAM_SIZE = 2;
    CreateMon(&TEAM[0], SPECIES_BULBASAUR, 5, 1, OTID_STRUCT_PLAYER_ID);
    CreateMon(&TEAM[1], SPECIES_CHARMANDER, 5, 1, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&TEAM[0]);
    GiveMonInitialMoveset(&TEAM[1]);
    RUN.phase = RUN_TUTOR;
    EXPECT(!RunTeachMove(0, MOVE_FLAMETHROWER, 2));
    EXPECT_EQ(RUN.phase, RUN_TUTOR);
    EXPECT(RunTeachMove(0, MOVE_PETAL_DANCE, 2));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_PP3), GetMovePP(MOVE_PETAL_DANCE));
    EXPECT_EQ(RUN.phase, RUN_TUTORED);
    RunContinue();
    EXPECT(!RunTeachMove(1, MOVE_DRAGON_DANCE, 2));
    EXPECT(!RunTeachMove(0, MOVE_SUBSTITUTE, 3));
    RUN.phase = RUN_TUTOR;
    SetMonMoveSlot(&TEAM[0], MOVE_LEECH_SEED, 3);
    EXPECT(RunTeachMove(0, MOVE_SUBSTITUTE, 0));
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_MOVE1), MOVE_SUBSTITUTE);
    EXPECT_EQ(GetMonData(&TEAM[0], MON_DATA_MOVE3), MOVE_PETAL_DANCE);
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
    static const u8 unlock[] = {5, 30, 30, 20, 20, 30, 40, 35, 35, 0, 0, 0, 30, 20, 25, 25, 20, 0, 0};
    u32 boss = BROCK;
    for (u32 i = BROCK; i <= GHOST_BOSS; i++)
        PARAMETRIZE { boss = i; }
    RUN.seed = 111 + boss;
    u32 signature = unlock[boss - BROCK] ? GetItemTMHMMoveId(gRunOpponents[boss].item) : MOVE_NONE;
    u32 signatures = 0, lateMachines = 0;
    for (u32 floor = 3; floor <= 24; floor += 3)
    {
        RUN.floor = floor;
        RUN.bosses[floor / 3 - 1] = boss;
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
                if (level >= unlock[boss - BROCK] && CanLearnTeachableMove(species, signature))
                    EXPECT(hasSignature);
                else if (hasSignature)
                    EXPECT(LevelMoveAt(species, level, signature));
                signatures += hasSignature;
            }
        }
    }
    if (signature)
        EXPECT(signatures > 0);
    EXPECT(lateMachines > 0);
}

TEST("Kanto run: gauntlet moves stay legal for all Champion variants and rotating partners")
{
    u32 variant = 0;
    for (u32 i = 0; i < 64; i++)
        PARAMETRIZE { variant = i; }
    static const u16 starters[] = {SPECIES_BLASTOISE, SPECIES_VENUSAUR, SPECIES_CHARIZARD};
    RUN.seed = variant;
    for (u32 floor = 26; floor <= 30; floor++)
    {
        RUN.floor = floor;
        RunGenerateEnemy();
        for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            u32 level = GetMonData(mon, MON_DATA_LEVEL);
            if (floor == 29 && i == 5)
                EXPECT_EQ(species, starters[variant % 3]);
            if (species == SPECIES_EXEGGUTOR)
            {
                EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_PSYCHIC);
                EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_GIGA_DRAIN);
            }
            u32 attacks = 0;
            for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + slot);
                EXPECT(move != MOVE_NONE);
                for (u32 j = 0; j < slot; j++)
                    EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + j));
                if (!LevelMoveAt(species, level, move))
                    EXPECT(CanLearnTeachableMove(species, move));
                if (GetMovePower(move))
                {
                    attacks++;
                    if (species == SPECIES_EXEGGUTOR || species == SPECIES_GENGAR || species == SPECIES_ALAKAZAM)
                        EXPECT_EQ(GetBattleMoveCategory(move), DAMAGE_CATEGORY_SPECIAL);
                }
            }
            EXPECT(attacks >= 2);
        }
    }
}

TEST("Kanto run: twenty-four recruits and fourteen choices include one before Oak")
{
    RunStartRegion(RUN_REGION_KANTO);
    u32 recruits = 0, choices = 0, wild = 0;
    for (u32 next = 2; next <= RUN_END; next++)
    {
        u32 phase = RunNextPhase(next, FALSE);
        if (phase == RUN_RECRUIT || phase == RUN_WILD)
        {
            wild += phase == RUN_WILD;
            EXPECT(next <= 25);
            EXPECT_EQ(phase, next % 3 == 2 ? RUN_WILD : RUN_RECRUIT);
            recruits++;
            phase = RunNextPhase(next, TRUE);
        }
        EXPECT_EQ(phase, next >= 25 || next % 3 == 0 ? RUN_REWARD : RUN_PREP);
        choices += phase == RUN_REWARD;
    }
    EXPECT_EQ(wild, 8);
    EXPECT_EQ(recruits, 24);
    EXPECT_EQ(choices, 14);
}

TEST("Kanto run: only the first trainer of each stage leads to a wild battle")
{
    for (u32 seed = 0; seed < 128; seed++)
    {
        RUN.seed = seed;
        RunSeedWild();
        for (u32 next = 1; next <= RUN_END; next++)
            EXPECT_EQ(RunHasWildEncounter(next), next <= 23 && next % 3 == 2);
    }
}

TEST("Kanto run: previous wild checkpoints finish before the new schedule takes over")
{
    RUN.wildSlots = 0xE;
    RUN.phase = RUN_WILD_RECRUIT;
    RUN.special = SPECIAL_PINKY;
    RUN.floor = 5;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
    RUN.floor = 6;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_PINKY);
    RUN.floor = 3;
    RUN.special = SPECIAL_GOLDIE;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_GOLDIE);
    RunUpdateWildSchedule();
    RUN.floor = 5;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
    RUN.wildSlots = 0xE;
    RUN.floor = 2;
    RUN.special = SPECIAL_GOLDIE;
    RunUpdateWildSchedule();
    RUN.floor = 5;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_GOLDIE);
}

static bool32 SameRecruit(struct Pokemon *foe, struct Pokemon *offer)
{
    const u32 fields[] = {MON_DATA_SPECIES, MON_DATA_PERSONALITY, MON_DATA_IVS, MON_DATA_HELD_ITEM,
                          MON_DATA_LEVEL, MON_DATA_IS_SHINY, MON_DATA_ABILITY_NUM, MON_DATA_EXP,
                          MON_DATA_MOVE1, MON_DATA_MOVE2, MON_DATA_MOVE3, MON_DATA_MOVE4,
                          MON_DATA_PP1, MON_DATA_PP2, MON_DATA_PP3, MON_DATA_PP4};
    for (u32 i = 0; i < ARRAY_COUNT(fields); i++)
        if (GetMonData(foe, fields[i]) != GetMonData(offer, fields[i]))
            return FALSE;
    return GetNature(foe) == GetNature(offer) && GetMonAbility(foe) == GetMonAbility(offer);
}

TEST("Kanto run: a wild opponent becomes the same boosted recruit and never joins Oak")
{
    u32 seed = 0;
    for (u32 i = 0; i < 48; i++)
        PARAMETRIZE { seed = i; }
    PARAMETRIZE { seed = 3821569909u; } // Shiny
    PARAMETRIZE { seed = 3821569918u; } // Mew
    RunStartRegion(RUN_REGION_KANTO);
    RUN.seed = seed;
    RUN.special = SPECIAL_NONE;
    RUN.floor = seed >= 48 ? 23 : 2 + seed % 8 * 3;
    RUN.draft = 3;
    RUN.phase = RUN_RECRUIT;
    RunGenerateOffers();
    struct Pokemon original = gRunOffers[0];
    RUN.phase = RUN_WILD;
    RunGenerateWild();
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 1);
    struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 species = GetMonData(foe, MON_DATA_SPECIES);
    u32 item = GetMonData(foe, MON_DATA_HELD_ITEM);
    EXPECT_EQ(species, GetMonData(&original, MON_DATA_SPECIES));
    EXPECT(GetNature(foe) % 6 != 0);
    if (species == SPECIES_MEW)
        EXPECT(GetNature(foe) == NATURE_TIMID || GetNature(foe) == NATURE_JOLLY
            || GetNature(foe) == NATURE_MODEST || GetNature(foe) == NATURE_BOLD);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(foe, MON_DATA_MOVE1 + i), GetMonData(&original, MON_DATA_MOVE1 + i));
    EXPECT_EQ(GetMonData(foe, MON_DATA_IS_SHINY), GetMonData(&original, MON_DATA_IS_SHINY));
    if (seed == 3821569909u)
        EXPECT(GetMonData(foe, MON_DATA_IS_SHINY));
    if (seed == 3821569918u)
        EXPECT_EQ(species, SPECIES_MEW);
    EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), RunLevel(RUN.floor));
    EXPECT_EQ(RunStageAtLevel(species, RunLevel(RUN.floor)), species);
    EXPECT_EQ(item, ITEM_NONE);
    EXPECT_EQ(GetMonData(foe, MON_DATA_HP), GetMonData(foe, MON_DATA_MAX_HP));
    for (u32 field = MON_DATA_HP_IV; field <= MON_DATA_SPDEF_IV; field++)
        EXPECT(GetMonData(foe, field) >= (GetMonData(foe, MON_DATA_IS_SHINY) ? 31 : 16));

    RUN.phase = RUN_WILD_RECRUIT;
    memset(gRunOffers, 0, sizeof(gRunOffers));
    RunGenerateOffers();
    EXPECT(SameRecruit(foe, &gRunOffers[0]));
    RunRecordDeclined(ARRAY_COUNT(gRunOffers));
    RunRecordDeclined(0);
    EXPECT_EQ(RUN.declinedCount, 0);
}

TEST("Kanto run: five independent global boosts are awarded at five-win intervals")
{
    RunStartRegion(RUN_REGION_KANTO);
    u32 battleFlags = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    const u16 flags[] = {B_FLAG_BADGE_BOOST_ATTACK, B_FLAG_BADGE_BOOST_DEFENSE,
                         B_FLAG_BADGE_BOOST_SPATK, B_FLAG_BADGE_BOOST_SPDEF, B_FLAG_BADGE_BOOST_SPEED};
    for (u32 floor = 1; floor <= RUN_END; floor++)
    {
        RunAwardMilestone(floor);
        for (u32 i = 0; i < NUM_BADGES; i++)
            EXPECT(!FlagGet(FLAG_BADGE01_GET + i));
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        {
            EXPECT_EQ(FlagGet(flags[i]), floor >= (i + 1) * 5);
            EXPECT_EQ(ShouldGetStatBadgeBoost(flags[i], B_BATTLER_0), floor >= (i + 1) * 5);
        }
    }
    gBattleTypeFlags = battleFlags;
}

TEST("Kanto run: continuing an old run preserves earned boosts without badges")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 16;
    RUN.phase = RUN_PREP;
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE05_GET);
    FlagSet(FLAG_BADGE07_GET);
    RunContinue();
    for (u32 i = 0; i < NUM_BADGES; i++)
        EXPECT(!FlagGet(FLAG_BADGE01_GET + i));
    EXPECT(FlagGet(B_FLAG_BADGE_BOOST_ATTACK));
    EXPECT(FlagGet(B_FLAG_BADGE_BOOST_DEFENSE));
    EXPECT(FlagGet(B_FLAG_BADGE_BOOST_SPATK));
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_SPDEF));
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_SPEED));
    RunStartRegion(RUN_REGION_KANTO);
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_ATTACK));
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_DEFENSE));
    EXPECT(!FlagGet(B_FLAG_BADGE_BOOST_SPATK));
}

static bool32 MatchesBossTeam(void)
{
    struct Pokemon *team = gParties[B_TRAINER_OPPONENT_A];
    if (!SameRecruit(&team[0], &gRunOffers[0]))
        return FALSE;
    for (u32 i = 1; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
        if (SameRecruit(&team[i], &gRunOffers[1]))
            return TRUE;
    return FALSE;
}

TEST("Kanto run: every stage offers the ace, an actual partner and a different family")
{
    u32 boss = 0;
    for (u32 i = BROCK; i < SLEEPER; i++)
        if (i != SILPH)
            PARAMETRIZE { boss = i; }
    for (u32 floor = 3; floor <= 24; floor += 3)
    {
        RUN.floor = floor;
        RUN.seed = floor * 31 + boss;
        RUN.bosses[floor / 3 - 1] = boss;
        RunGenerateEnemy();
        RUN.phase = RUN_RECRUIT;
        RUN.floor++;
        RunGenerateOffers();
        u32 family[3];
        for (u32 i = 0; i < 3; i++)
        {
            u32 species = GetMonData(&gRunOffers[i], MON_DATA_SPECIES);
            EXPECT(species && species < SPECIES_MEWTWO);
            u32 level = GetMonData(&gRunOffers[i], MON_DATA_LEVEL);
            EXPECT_EQ(species, i < 2 ? RunBossStageAtLevel(species, level) : RunStageAtLevel(species, level));
            family[i] = RunStageAtLevel(species, 1);
            for (u32 j = 0; j < i; j++)
                EXPECT(family[j] != family[i]);
        }
        EXPECT(MatchesBossTeam());
        struct Pokemon ace = gRunOffers[0], partner = gRunOffers[1];
        ZeroEnemyPartyMons();
        memset(gRunOffers, 0, sizeof(gRunOffers));
        RunGenerateOffers();
        EXPECT(SameRecruit(&ace, &gRunOffers[0]));
        EXPECT(SameRecruit(&partner, &gRunOffers[1]));
    }
}

TEST("Kanto run: special recruits carry exclusive items and respect evolution levels")
{
    u32 boss = 0;
    PARAMETRIZE { boss = SLEEPER; }
    PARAMETRIZE { boss = GHOST_BOSS; }
    EXPECT_EQ(gRunOpponents[SLEEPER].item, ITEM_POKE_FLUTE);
    for (u32 floor = 3; floor <= 24; floor += 3)
    {
        RUN.floor = floor;
        RUN.bosses[floor / 3 - 1] = boss;
        RunGenerateEnemy();
        RUN.phase = RUN_RECRUIT;
        RUN.floor++;
        RunGenerateOffers();
        u32 level = RunLevel(RUN.floor);
        EXPECT(MatchesBossTeam());
        if (boss == SLEEPER)
            for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
                EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
        u32 ghosts = 0;
        for (u32 i = 0; i < 3; i++)
        {
            u32 species = GetMonData(&gRunOffers[i], MON_DATA_SPECIES);
            u32 item = GetMonData(&gRunOffers[i], MON_DATA_HELD_ITEM);
            if (boss == SLEEPER)
            {
                EXPECT_EQ(species, SPECIES_SNORLAX);
                EXPECT_EQ(item, ITEM_LEFTOVERS);
            }
            else if (!i)
            {
                EXPECT_EQ(species, level < 28 ? SPECIES_CUBONE : SPECIES_MAROWAK);
                EXPECT_EQ(item, ITEM_THICK_CLUB);
            }
            else
            {
                EXPECT_EQ(RunStageAtLevel(species, 1), SPECIES_GASTLY);
                u32 actualLevel = GetMonData(&gRunOffers[i], MON_DATA_LEVEL);
                EXPECT_EQ(species, i == 1 ? RunBossStageAtLevel(species, actualLevel) : RunStageAtLevel(species, actualLevel));
                ghosts += species == SPECIES_GENGAR;
            }
        }
        // The second offer is a boss replay. Only the third uses the regular gate.
        bool32 replayGengar = GetMonData(&gRunOffers[1], MON_DATA_SPECIES) == SPECIES_GENGAR;
        EXPECT_EQ(ghosts, boss == GHOST_BOSS && (replayGengar || level >= 35));
    }
}

TEST("Kanto run: gauntlet anchors stay fixed while partners and attacks rotate")
{
    u32 floor = 0;
    for (u32 i = 26; i <= 30; i++)
        PARAMETRIZE { floor = i; }
    RUN.floor = floor;
    u32 changed = 0;
    u16 first[PARTY_SIZE][5] = {};
    for (u32 seed = 0; seed < 12; seed++)
    {
        RUN.seed = seed;
        RunGenerateEnemy();
        for (u32 i = 0; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            if (floor <= 27 && i < 3)
                EXPECT_EQ(species, gRunOpponents[gRunOpponent].pool[i]);
            if (!seed)
                first[i][4] = species;
            if (first[i][4] != species)
                changed |= 1u << i;
            u32 special = 0;
            for (u32 j = 0; j < 4; j++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
                if (!seed) first[i][j] = move;
                if (first[i][j] != move) changed |= 64;
                if (floor == 30)
                {
                    EXPECT(GetMovePower(move) && move != MOVE_OVERHEAT);
                    if (!j) EXPECT_EQ(move, MOVE_PSYCHIC);
                    special += GetBattleMoveCategory(move) == DAMAGE_CATEGORY_SPECIAL;
                }
                if (floor == 28)
                {
                    const u16 pair[][2] = {{MOVE_ICE_BEAM, MOVE_BLIZZARD}, {MOVE_THUNDERBOLT, MOVE_THUNDER}, {MOVE_FLAMETHROWER, MOVE_FIRE_BLAST}};
                    if (j < 2) EXPECT_EQ(move, pair[i][j]);
                    if (j == 2) EXPECT_EQ(GetMoveType(move), TYPE_FLYING);
                    if (j == 3) EXPECT_EQ(GetMovePower(move), 0);
                }
            }
            if (floor == 30) EXPECT(special >= 3);
        }
    }
    EXPECT(changed & 64);
    if (floor <= 27) EXPECT_EQ(changed & 63, 24);
}

TEST("Kanto run: only Ditto has a post-FireRed ability, including on old saves")
{
    u32 pairs = 0;
    for (u32 species = SPECIES_BULBASAUR; species <= SPECIES_MEW; species++)
    {
        u32 first = GetSpeciesAbility(species, 0);
        u32 second = GetSpeciesAbility(species, 1);
        if (species == SPECIES_DITTO)
        {
            EXPECT_EQ(first, ABILITY_IMPOSTER);
            EXPECT_EQ(second, ABILITY_NONE);
        }
        else
            EXPECT(first != ABILITY_NONE && first < ABILITIES_COUNT_GEN3);
        EXPECT(second < ABILITIES_COUNT_GEN3 && second != first);
        EXPECT_EQ(GetSpeciesAbility(species, 2), ABILITY_NONE);
        pairs += second != ABILITY_NONE;
        for (u32 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            u32 ability = GetAbilityBySpecies(species, slot);
            EXPECT_EQ(ability, slot == 1 && second ? second : first);
            EXPECT_EQ(ability == ABILITY_RUN_AWAY, species == SPECIES_EEVEE);
            EXPECT(ability != ABILITY_ILLUMINATE && ability != ABILITY_STENCH && ability != ABILITY_LIGHTNING_ROD);
        }
    }
    EXPECT_EQ(pairs, 40);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_KANGASKHAN, 1), ABILITY_EARLY_BIRD);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_MR_MIME, 1), ABILITY_SOUNDPROOF);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_RATTATA, 0), ABILITY_GUTS);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_RATICATE, 1), ABILITY_GUTS);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_PONYTA, 0), ABILITY_FLASH_FIRE);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_DODUO, 0), ABILITY_EARLY_BIRD);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_MUK, 0), ABILITY_STICKY_HOLD);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_STARMIE, 0), ABILITY_NATURAL_CURE);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_MAROWAK, 1), ABILITY_ROCK_HEAD);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_RHYHORN, 0), ABILITY_ROCK_HEAD);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_MEOWTH, 0), ABILITY_PICKUP);
}

TEST("Kanto run: both useful Growlithe abilities remain available through evolution")
{
    struct Pokemon mon;
    for (u32 pid = 2; pid <= 3; pid++)
    {
        CreateMon(&mon, SPECIES_GROWLITHE, 15, pid, OTID_STRUCT_PLAYER_ID);
        u32 ability = pid & 1 ? ABILITY_FLASH_FIRE : ABILITY_INTIMIDATE;
        EXPECT_EQ(GetMonAbility(&mon), ability);
        u16 evolved = SPECIES_ARCANINE;
        SetMonData(&mon, MON_DATA_SPECIES, &evolved);
        EXPECT_EQ(GetMonAbility(&mon), ability);
    }
}

TEST("Kanto run: Oak samples declined trainer and boss offers, excluding starters and chosen slots")
{
    RunStartRegion(RUN_REGION_KANTO);
    RunGenerateOffers();
    RunRecordDeclined(1);
    EXPECT_EQ(RUN.declinedCount, 0);
    RUN.phase = RUN_RECRUIT;
    for (u32 floor = 2; floor <= 25; floor++)
    {
        RUN.floor = floor;
        for (u32 i = 0; i < 3; i++)
        {
            u32 species = floor % 3 == 1 ? SPECIES_GASTLY : SPECIES_PIDGEY;
            CreateMon(&gRunOffers[i], species, 10, 3 * floor + i, OTID_STRUCT_PLAYER_ID);
        }
        RunRecordDeclined(floor == 2 ? 3 : 1);
        EXPECT_EQ(RUN.declinedCount, 2 * floor - 1);
        if (floor == 2)
            EXPECT_EQ(RUN.oakTeam[1].personality, 7);
        if (floor == 4)
            EXPECT_EQ(RUN.oakTeam[5].species, SPECIES_GASTLY);
    }
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 pid = RUN.oakTeam[i].personality;
        EXPECT(pid >= 6 && pid <= 77);
        EXPECT(pid == 7 || pid % 3 != 1);
        for (u32 j = 0; j < i; j++)
            EXPECT(pid != RUN.oakTeam[j].personality);
    }
}

TEST("Kanto run: Oak evolves six actual partners and uses only natural attacks on replay")
{
    const u8 offers[] = {SPECIES_GASTLY, SPECIES_MAGIKARP, SPECIES_VULPIX, SPECIES_DRATINI, SPECIES_EEVEE, SPECIES_DITTO};
    const u8 finals[] = {SPECIES_GENGAR, SPECIES_GYARADOS, SPECIES_NINETALES, SPECIES_DRAGONITE, SPECIES_NONE, SPECIES_DITTO};
    RunStartRegion(RUN_REGION_KANTO);
    RUN.seed = 702;
    RUN.phase = RUN_RECRUIT;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        CreateMon(&gRunOffers[i % 3], offers[i], 10, 900 + i, OTID_STRUCT_PLAYER_ID);
        if (i % 3 == 2)
        {
            RUN.floor = 2 + i / 3;
            RunRecordDeclined(3);
        }
    }
    RUN.floor = 25;
    u32 seen = 0;
    u16 moves[PARTY_SIZE][MAX_MON_MOVES];
    u32 order[PARTY_SIZE];
    for (u32 replay = 0; replay < 2; replay++)
    {
        RunGenerateEnemy();
        EXPECT_EQ(gRunOpponent, PROF_OAK);
        EXPECT_EQ(gRunOpponents[PROF_OAK].item, ITEM_FULL_HEAL);
        EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 6);
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            u32 index = GetMonData(mon, MON_DATA_PERSONALITY) - 900;
            EXPECT(index < PARTY_SIZE);
            u32 species = GetMonData(mon, MON_DATA_SPECIES);
            if (finals[index])
                EXPECT_EQ(species, finals[index]);
            else
                EXPECT(species == SPECIES_JOLTEON || species == SPECIES_VAPOREON || species == SPECIES_FLAREON);
            EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 61);
            EXPECT_EQ(GetMonData(mon, MON_DATA_IVS), RUN.oakTeam[index].ivs);
            seen |= 1 << index;
            if (replay) EXPECT_EQ(order[i], index);
            order[i] = index;
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
                if (replay) EXPECT_EQ(moves[i][j], move);
                moves[i][j] = move;
                if (!j) EXPECT(move != MOVE_NONE);
                if (!move) continue;
                bool32 legal = LevelMoveAt(species, 61, move) || LevelMoveAt(offers[index], 61, move);
                if (species == SPECIES_GENGAR) legal |= LevelMoveAt(SPECIES_HAUNTER, 61, move);
                if (species == SPECIES_DRAGONITE) legal |= LevelMoveAt(SPECIES_DRAGONAIR, 61, move);
                EXPECT(legal);
            }
        }
        EXPECT_EQ(seen, 63);
    }
}

TEST("Kanto run: special forms retain Kanto graphics, learnsets and Dex identity")
{
    for (u32 form = SPECIES_PIKACHU_ASH; form < SPECIES_MISSINGNO; form++)
    {
        u32 base = GetBaseSpecies(form);
        EXPECT(base && base <= SPECIES_MEW);
        EXPECT(gSpeciesInfo[form].frontPic == gSpeciesInfo[base].frontPic);
        EXPECT_EQ((u32)gSpeciesInfo[form].natDexNum, gSpeciesInfo[base].natDexNum);
        const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(base);
        for (u32 i = 0; list[i].move != LEVEL_UP_MOVE_END; i++)
            EXPECT(LevelMoveAt(form, list[i].level, list[i].move));
        EXPECT(GetSpeciesTeachableLearnset(form) == GetSpeciesTeachableLearnset(base));
        EXPECT_EQ(GetSpeciesAbility(form, 1), ABILITY_NONE);
    }
}

TEST("Kanto run: both stages of Doodles add sleep attacks without changing regular recruits")
{
    const u16 forms[] = {SPECIES_JIGGLYPUFF_MARKER, SPECIES_WIGGLYTUFF_MARKER};
    for (u32 i = 0; i < ARRAY_COUNT(forms); i++)
    {
        u32 species = forms[i];
        EXPECT(!LevelMoveAt(species, 17, MOVE_DREAM_EATER));
        EXPECT(LevelMoveAt(species, 18, MOVE_DREAM_EATER));
        EXPECT(!LevelMoveAt(species, 24, MOVE_NIGHTMARE));
        EXPECT(LevelMoveAt(species, 25, MOVE_NIGHTMARE));
        EXPECT(!LevelMoveAt(GetBaseSpecies(species), MAX_LEVEL, MOVE_DREAM_EATER));
        EXPECT(!LevelMoveAt(GetBaseSpecies(species), MAX_LEVEL, MOVE_NIGHTMARE));
    }
}

TEST("Kanto run: only evolving Goldie grants Intimidate and both stages grow fast")
{
    struct Pokemon mon;
    bool32 cancel = TRUE;
    CreateMon(&mon, SPECIES_MAGIKARP_GOLD, 20, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_SWIFT_SWIM);
    EXPECT_EQ(gSpeciesInfo[SPECIES_MAGIKARP_GOLD].growthRate, GROWTH_FAST);
    u32 to = GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO);
    EXPECT_EQ(to, SPECIES_GYARADOS_GOLD);
    SetMonData(&mon, MON_DATA_SPECIES, &to);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_INTIMIDATE);
    EXPECT_EQ(gSpeciesInfo[to].growthRate, GROWTH_FAST);
    EXPECT_EQ(gSpeciesInfo[SPECIES_GYARADOS].growthRate, GROWTH_SLOW);
}

TEST("Kanto run: every enabled special matches its saved recruit and fixed slot")
{
    u32 id = 0;
    for (u32 i = 1; i < SPECIAL_KANTO_END; i++)
        if (gRunSpecials[i].species)
            PARAMETRIZE { id = i; }
    RunStartRegion(RUN_REGION_KANTO);
    RUN.special = id;
    RUN.floor = RunSpecialFloor(id);
    RUN.phase = RUN_WILD;
    const struct RunSpecialData *data = &gRunSpecials[id];
    RunGenerateWild();
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count && count <= PARTY_SIZE);
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    struct Pokemon *foe = id == SPECIAL_CLONES ? party : &party[count - (id == SPECIAL_GOLDIE ? 2 : 1)];
    EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), data->species);
    EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), RunLevel(RUN.floor) + data->extraLevels);
    EXPECT_EQ(GetNature(foe), data->nature);
    EXPECT_EQ(GetMonData(foe, MON_DATA_IVS), 0x3FFFFFFF);
    if (data->shiny)
        EXPECT(GetMonData(foe, MON_DATA_IS_SHINY));
    if (id == SPECIAL_ROCKET)
    {
        EXPECT_EQ(count, 3);
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_EKANS);
        EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_KOFFING);
        EXPECT_EQ(GetMonAbility(foe), ABILITY_PAYDAY);
        EXPECT_EQ(GetMonData(foe, MON_DATA_HELD_ITEM), ITEM_AMULET_COIN);
        EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), 14);
        EXPECT(MonKnowsMove(foe, MOVE_PAY_DAY));
    }
    if (id == SPECIAL_GOLDIE)
    {
        EXPECT_EQ(count, 5);
        EXPECT_EQ(GetMonData(&party[4], MON_DATA_SPECIES), SPECIES_GYARADOS);
        EXPECT_EQ(GetMonAbility(foe), ABILITY_SWIFT_SWIM);
    }
    RUN.phase = RUN_WILD_RECRUIT;
    memset(gRunOffers, 0, sizeof(gRunOffers));
    RunGenerateOffers();
    EXPECT(SameRecruit(foe, &gRunOffers[0]));
    EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_HELD_ITEM), data->item);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_MOVE1 + i), data->moves[i]);
    RunRecordDeclined(3);
    EXPECT_EQ(RUN.declinedCount, 0);
    RUN.floor++;
    EXPECT_EQ(RunCurrentSpecial(), SPECIAL_NONE);
}

TEST("Kanto run: MissingNo. is a solo ghost with two Water Guns and Mew's move pools")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.special = SPECIAL_MISSINGNO;
    RUN.floor = RunSpecialFloor(RUN.special);
    RUN.phase = RUN_WILD;
    RunGenerateWild();
    EXPECT_EQ(RUN.floor, 14);
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 1);
    EXPECT(gRunSpecials[RUN.special].trainer == NULL);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    EXPECT_EQ(species, SPECIES_MISSINGNO);
    EXPECT_EQ(SpeciesToPokedexNum(species), 0);
    GetSetPokedexFlag(NATIONAL_DEX_NONE, FLAG_SET_SEEN);
    EXPECT(!GetSetPokedexFlag(NATIONAL_DEX_NONE, FLAG_GET_SEEN));
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 35);
    EXPECT_EQ(GetMonAbility(mon), ABILITY_ITEM_DUPE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_RARE_CANDY);
    EXPECT_EQ(GetNature(mon), NATURE_NAUGHTY);
    EXPECT_EQ(GetSpeciesType(species, 0), TYPE_NORMAL);
    EXPECT_EQ(GetSpeciesType(species, 1), TYPE_FLYING);
    const u16 stats[] = {33, 136, 8, 73, 125, 65};
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetSpeciesBaseStat(species, i), stats[i]);
    const u16 moves[] = {MOVE_WATER_GUN, MOVE_WATER_GUN, MOVE_SKY_ATTACK, MOVE_TRI_ATTACK};
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + i), moves[i]);
    EXPECT(GetSpeciesLevelUpLearnset(species) == GetSpeciesLevelUpLearnset(SPECIES_MEW));
    EXPECT(GetSpeciesTeachableLearnset(species) == GetSpeciesTeachableLearnset(SPECIES_MEW));
    struct Pokemon mew = *mon;
    u16 base = SPECIES_MEW;
    SetMonData(&mew, MON_DATA_SPECIES, &base);
    struct RunTutorList actual, expected;
    RunTutorMoves(mon, &actual);
    RunTutorMoves(&mew, &expected);
    EXPECT_EQ(actual.count, expected.count);
    for (u32 i = 0; i < actual.count; i++)
        EXPECT_EQ(actual.moves[i], expected.moves[i]);
}

TEST("Kanto run: Item Dupe copies the benched holder's item once on about a quarter of seeds")
{
    SetBagItemsPointers();
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 14;
    RUN.phase = RUN_READY;
    TEAM_SIZE = 2;
    CreateMon(&TEAM[0], SPECIES_MEW, 35, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&TEAM[1], SPECIES_MISSINGNO, 35, 0, OTID_STRUCT_PLAYER_ID);
    u16 item = ITEM_AMULET_COIN;
    SetMonData(&TEAM[0], MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(RunHeldBonuses().dupeItem, ITEM_NONE);
    EXPECT_EQ(RunDuplicateItem(ITEM_NONE), ITEM_NONE);
    SetMonData(&TEAM[1], MON_DATA_HELD_ITEM, &item);
    struct RunBonuses bonuses = RunHeldBonuses();
    EXPECT_EQ(bonuses.amuletCoins, 2);
    EXPECT_EQ(bonuses.dupeItem, item);
    u32 copies = 0, hit = 0;
    for (RUN.seed = 1; RUN.seed <= 512; RUN.seed++)
    {
        if (RunDuplicateItem(bonuses.dupeItem))
        {
            copies++;
            hit = RUN.seed;
            EXPECT_EQ(CountTotalItemQuantityInBag(item), 1);
            EXPECT(RemoveBagItem(item, 1));
        }
    }
    EXPECT(copies > 90 && copies < 165);
    RUN.seed = hit;
    item = ITEM_RARE_CANDY;
    SetMonData(&TEAM[1], MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(RunDuplicateItem(RunHeldBonuses().dupeItem), item);
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_HELD_ITEM), item);
    EXPECT_EQ(CountTotalItemQuantityInBag(item), 1);
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(item)];
    for (u32 i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_LEFTOVERS, 1);
    EXPECT_EQ(RunDuplicateItem(item), ITEM_NONE);
    EXPECT_EQ(GetMonData(&TEAM[1], MON_DATA_HELD_ITEM), item);
}

TEST("Kanto run: New Island offers the same three clones after victory and reload")
{
    const u16 species[] = {SPECIES_VENUSAUR_CLONE, SPECIES_CHARIZARD_CLONE, SPECIES_BLASTOISE_CLONE};
    const u16 moves[] = {MOVE_FRENZY_PLANT, MOVE_BLAST_BURN, MOVE_HYDRO_CANNON};
    const u16 items[] = {ITEM_MIRACLE_SEED, ITEM_CHARCOAL, ITEM_MYSTIC_WATER};
    RunStartRegion(RUN_REGION_KANTO);
    RUN.special = SPECIAL_CLONES;
    RUN.floor = RunSpecialFloor(RUN.special);
    RUN.phase = RUN_WILD;
    RunGenerateWild();
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 3);
    RUN.phase = RUN_WILD_RECRUIT;
    RunGenerateOffers();
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        struct Pokemon *mon = &gRunOffers[i];
        struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][i];
        EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), species[i]);
        EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), species[i]);
        EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(foe, MON_DATA_PERSONALITY));
        EXPECT_EQ(GetMonData(mon, MON_DATA_IVS), 0x3FFFFFFF);
        EXPECT_EQ(GetMonAbility(mon), ABILITY_CLONE);
        EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), items[i]);
        EXPECT(MonKnowsMove(foe, moves[i]));
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), moves[i]);
        SetMonMoveSlot(mon, MOVE_TACKLE, 0);
        struct RunTutorList list;
        RunTutorMoves(mon, &list);
        EXPECT(TutorOffers(&list, moves[i]));
    }
}

TEST("Kanto run: Rocket Pay Day adds 45 percent plus 15 per Amulet Coin")
{
    RunStartRegion(RUN_REGION_KANTO);
    RUN.floor = 10;
    gRunOpponent = BROCK;
    struct RunBonuses bonuses = {.payDayMultiplier = 3};
    EXPECT_EQ(RunCalculateRewards(bonuses).moneyPercent, 45);
    bonuses.amuletCoins = 1;
    EXPECT_EQ(RunCalculateRewards(bonuses).money, 4160);
    bonuses.amuletCoins = 3;
    EXPECT_EQ(RunCalculateRewards(bonuses).moneyPercent, 90);
}

TEST("Kanto run: one quarter of seeds schedule a single special among eight wild slots")
{
    u32 hits[SPECIAL_KANTO_END] = {};
    for (u32 seed = 1; seed <= 2048; seed++)
    {
        RUN.seed = seed;
        RUN.phase = RUN_WILD;
        RunSeedWild();
        u32 id = RUN.special;
        EXPECT(id < SPECIAL_KANTO_END);
        hits[id]++;
        u32 slots = RUN.wildSlots;
        RunSeedWild();
        EXPECT_EQ(RUN.special, id);
        EXPECT_EQ(RUN.wildSlots, slots);
        EXPECT_EQ(__builtin_popcount(slots), 8);
        u32 count = 0;
        for (RUN.floor = 2; RUN.floor <= RUN_END; RUN.floor++)
        {
            if (!RunCurrentSpecial())
                continue;
            EXPECT(RunHasWildEncounter(RUN.floor));
            EXPECT_EQ(RUN.floor, RunSpecialFloor(id));
            count++;
        }
        EXPECT_EQ(count, id != SPECIAL_NONE);
    }
    // Broad distribution checks over fixed seeds catch bias and unreachable slots.
    EXPECT(hits[SPECIAL_NONE] > 1450 && hits[SPECIAL_NONE] < 1620);
    for (u32 i = 1; i < SPECIAL_KANTO_END; i++)
        EXPECT(hits[i] >= 15 && hits[i] <= 75);
}

TEST("Kanto run: special evolutions retain their identity and locked Surf stays exclusive to Puka")
{
    const u16 paths[][3] = {
        {SPECIES_MEOWTH_ROCKET, ITEM_NONE, SPECIES_PERSIAN_ROCKET},
        {SPECIES_PIKACHU_ASH, ITEM_THUNDER_STONE, SPECIES_RAICHU_ASH},
        {SPECIES_PIKACHU_PUKA, ITEM_THUNDER_STONE, SPECIES_RAICHU_PUKA},
        {SPECIES_JIGGLYPUFF_MARKER, ITEM_MOON_STONE, SPECIES_WIGGLYTUFF_MARKER},
        {SPECIES_HAUNTER_JOKER, ITEM_LINKING_CORD, SPECIES_GENGAR_JOKER},
        {SPECIES_SQUIRTLE_SQUAD, ITEM_NONE, SPECIES_WARTORTLE_SQUAD},
        {SPECIES_WARTORTLE_SQUAD, ITEM_NONE, SPECIES_BLASTOISE_SQUAD},
    };
    for (u32 i = 0; i < ARRAY_COUNT(paths); i++)
    {
        bool32 cancel = TRUE;
        struct Pokemon mon;
        CreateMon(&mon, paths[i][0], 40, 1, OTID_STRUCT_PLAYER_ID);
        u32 to = GetEvolutionTargetSpecies(&mon, paths[i][1] ? EVO_MODE_ITEM_USE : EVO_MODE_NORMAL,
                                           paths[i][1], NULL, &cancel, CHECK_EVO);
        EXPECT_EQ(to, paths[i][2]);
        EXPECT_EQ(GetMonAbility(&mon), GetSpeciesAbility(to, 0));
    }
    EXPECT(RunLockedMove(SPECIES_PIKACHU_PUKA, MOVE_SURF));
    EXPECT(RunLockedMove(SPECIES_RAICHU_PUKA, MOVE_SURF));
    EXPECT(!RunLockedMove(SPECIES_PIKACHU_ASH, MOVE_SURF));
    EXPECT(!RunLockedMove(SPECIES_PIKACHU_PUKA, MOVE_AGILITY));
}

// The battle DSL redefines PARAMETRIZE for battle scenarios.
#include "test/battle.h"

SINGLE_BATTLE_TEST("Kanto run: Smiley copies its target while retaining its own HP")
{
    GIVEN {
        ASSUME(GetSpeciesBaseStat(SPECIES_DITTO_SMILEY, STAT_HP) == 255);
        ASSUME(GetSpeciesBaseStat(SPECIES_DITTO, STAT_HP) == 48);
        PLAYER(SPECIES_DITTO_SMILEY) { Moves(MOVE_TRANSFORM); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_BULBASAUR) { Moves(MOVE_GROWL); }
    } WHEN {
        TURN { MOVE(player, moveSlot: 0); MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_IMPOSTER);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_BULBASAUR);
        EXPECT_EQ(player->maxHP, 500);
        EXPECT_EQ(player->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Rocket Pay Day hits like a 120 power Normal move", s16 damage)
{
    enum Species species = SPECIES_MEOWTH;
    enum Move move = MOVE_PAY_DAY;
    PARAMETRIZE { species = SPECIES_MEOWTH; move = MOVE_PAY_DAY; }
    PARAMETRIZE { species = SPECIES_MEOWTH_ROCKET; move = MOVE_PAY_DAY; }
    PARAMETRIZE { species = SPECIES_MEOWTH_ROCKET; move = MOVE_DOUBLE_EDGE; }
    PARAMETRIZE { species = SPECIES_MEOWTH; move = MOVE_DOUBLE_EDGE; }
    GIVEN {
        ASSUME(GetMovePower(MOVE_DOUBLE_EDGE) == 120);
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Clone turns 40 power Water Gun into 60 power before STAB", s16 damage)
{
    enum Species species = SPECIES_NONE;
    enum Move move = MOVE_NONE;
    PARAMETRIZE { species = SPECIES_BLASTOISE_CLONE; move = MOVE_WATER_GUN; }
    PARAMETRIZE { species = SPECIES_BLASTOISE; move = MOVE_WATER_PULSE; }
    GIVEN {
        ASSUME(GetMovePower(MOVE_WATER_GUN) == 40);
        ASSUME(GetMovePower(MOVE_WATER_PULSE) == 60);
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Clone boosts both matching types and leaves coverage alone", s16 damage)
{
    enum Species species = SPECIES_NONE;
    enum Move move = MOVE_NONE;
    const u16 moves[] = {MOVE_FLAMETHROWER, MOVE_WING_ATTACK, MOVE_DRAGON_CLAW};
    for (u32 j = 0; j < ARRAY_COUNT(moves); j++)
    {
        PARAMETRIZE { species = SPECIES_CHARIZARD; move = moves[j]; }
        PARAMETRIZE { species = SPECIES_CHARIZARD_CLONE; move = moves[j]; }
    }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_GT(results[3].damage, results[2].damage);
        EXPECT_EQ(results[5].damage, results[4].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: lead Ditto can use the copied attack on turn one")
{
    GIVEN {
        PLAYER(SPECIES_DITTO) { Moves(MOVE_TRANSFORM); }
        OPPONENT(SPECIES_BULBASAUR) { Moves(MOVE_TACKLE, MOVE_GROWL); }
    } WHEN {
        TURN { MOVE(player, moveSlot: 0); MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_BULBASAUR);
    }
}

SINGLE_BATTLE_TEST("Kanto run: enemy Ditto automatically transforms on switching in")
{
    GIVEN {
        PLAYER(SPECIES_BULBASAUR) { Moves(MOVE_GROWL); }
        OPPONENT(SPECIES_RATTATA);
        OPPONENT(SPECIES_DITTO) { Moves(MOVE_TRANSFORM); }
    } WHEN {
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_GROWL); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_BULBASAUR);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Champion grants Focus Energy without an Attack boost")
{
    GIVEN {
        PLAYER(SPECIES_PRIMEAPE_CHAMP);
        OPPONENT(SPECIES_RATTATA);
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_CHAMPION);
    } THEN {
        EXPECT_EQ((u32)player->volatiles.criticalHitBoost, CRIT_BOOST_TWO_STAGES);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Bubble Power boosts only the three signature attacks", s16 damage)
{
    enum Species species = SPECIES_NONE;
    enum Move move = MOVE_NONE;
    const u16 moves[] = {MOVE_BUBBLE, MOVE_BUBBLE_BEAM, MOVE_WATER_PULSE, MOVE_SURF};
    for (u32 j = 0; j < ARRAY_COUNT(moves); j++)
    {
        PARAMETRIZE { species = SPECIES_MEW; move = moves[j]; }
        PARAMETRIZE { species = SPECIES_MEW_BUBBLE; move = moves[j]; }
    }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        for (u32 j = 0; j < 6; j += 2)
            EXPECT_GT(results[j + 1].damage, results[j].damage);
        EXPECT_EQ(results[6].damage, results[7].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Never Give Up works once even after full recovery")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU_ASH) { MaxHP(100); HP(100); }
        PLAYER(SPECIES_RAICHU);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS); }
        TURN { MOVE(player, MOVE_RECOVER); }
        TURN { MOVE(player, MOVE_RECOVER); }
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS); SEND_OUT(player, 1); }
    } SCENE {
        HP_BAR(player, hp: 1);
        ABILITY_POPUP(player, ABILITY_NEVER_GIVE_UP);
        HP_BAR(player, hp: 100);
        HP_BAR(player, hp: 0);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Lullaby uses 100 base accuracy and drains sleeping foes")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    GIVEN {
        PLAYER(SPECIES_JIGGLYPUFF_MARKER);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_SING); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_LULLABY);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP - opponent->maxHP / 8);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Jokester gives status priority and a 30 percent flinch")
{
    PASSES_RANDOMLY(3, 10, RNG_STENCH);
    GIVEN {
        PLAYER(SPECIES_HAUNTER_JOKER) { Speed(10); }
        OPPONENT(SPECIES_RATTATA) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_GROWL); MOVE(opponent, MOVE_TAIL_WHIP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
        MESSAGE("The opposing Rattata flinched and couldn't move!");
    }
}

SINGLE_BATTLE_TEST("Kanto run: Squirtle Squad boosts Water and Dark but leaves Normal alone", s16 damage)
{
    enum Species species = SPECIES_NONE;
    enum Move move = MOVE_NONE;
    const u16 moves[] = {MOVE_SURF, MOVE_BITE, MOVE_TACKLE};
    for (u32 j = 0; j < ARRAY_COUNT(moves); j++)
    {
        PARAMETRIZE { species = SPECIES_SQUIRTLE; move = moves[j]; }
        PARAMETRIZE { species = SPECIES_SQUIRTLE_SQUAD; move = moves[j]; }
    }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_GT(results[3].damage, results[2].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Titanic reduces neutral attack damage by a quarter", s16 damage)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_TENTACRUEL; }
    PARAMETRIZE { species = SPECIES_TENTACRUEL_GIANT; }
    GIVEN {
        PLAYER(SPECIES_SNORLAX);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_BODY_SLAM); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.75), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Lullaby Sing still checks accuracy stages")
{
    PASSES_RANDOMLY(75, 100, RNG_ACCURACY);
    GIVEN {
        PLAYER(SPECIES_JIGGLYPUFF_MARKER);
        OPPONENT(SPECIES_RATTATA);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SAND_ATTACK); }
        TURN { MOVE(player, MOVE_SING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SING, player);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Soundproof still blocks Lullaby Sing")
{
    GIVEN {
        PLAYER(SPECIES_JIGGLYPUFF_MARKER);
        OPPONENT(SPECIES_VOLTORB) { Ability(ABILITY_SOUNDPROOF); }
    } WHEN {
        TURN { MOVE(player, MOVE_SING); }
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Jokester respects Inner Focus")
{
    GIVEN {
        PLAYER(SPECIES_HAUNTER_JOKER);
        OPPONENT(SPECIES_DRAGONITE) { Ability(ABILITY_INNER_FOCUS); }
    } WHEN {
        TURN { MOVE(player, MOVE_GROWL, WITH_RNG(RNG_STENCH, TRUE)); MOVE(opponent, MOVE_TAIL_WHIP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAIL_WHIP, opponent);
    }
}

SINGLE_BATTLE_TEST("Kanto run: Jokester cannot flinch a foe after missing Hypnosis")
{
    GIVEN {
        PLAYER(SPECIES_HAUNTER_JOKER);
        OPPONENT(SPECIES_RATTATA);
    } WHEN {
        TURN { MOVE(player, MOVE_HYPNOSIS, hit: FALSE); MOVE(opponent, MOVE_TAIL_WHIP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAIL_WHIP, opponent);
    }
}

SINGLE_BATTLE_TEST("Kanto run: successful Spite and Calm Mind can both trigger Jokester")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPITE; }
    PARAMETRIZE { move = MOVE_CALM_MIND; }
    PASSES_RANDOMLY(3, 10, RNG_STENCH);
    GIVEN {
        PLAYER(SPECIES_HAUNTER_JOKER) { Speed(10); }
        OPPONENT(SPECIES_RATTATA) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_SLUDGE); MOVE(opponent, MOVE_TAIL_WHIP); }
        TURN { MOVE(player, move); MOVE(opponent, MOVE_TAIL_WHIP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        MESSAGE("The opposing Rattata flinched and couldn't move!");
    }
}

TEST("Kanto run: choosing a region waits for a playable selection")
{
    RunChooseRegion();
    EXPECT(!RunCanContinue());
    EXPECT(RunRegionEnabled(RUN_REGION_KANTO));
    EXPECT(RunRegionEnabled(RUN_REGION_JOHTO));
    EXPECT(!RunRegionEnabled(RUN_REGION_COUNT));
    EXPECT(!RunStartRegion(RUN_REGION_COUNT));
    EXPECT(!RunCanContinue());
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RUN.region, RUN_REGION_KANTO);
    EXPECT_EQ(RUN.phase, RUN_DRAFT);
    EXPECT_EQ(RUN.floor, 1);
    EXPECT(RunCanContinue());
}

TEST("Kanto run: blocked selections preserve the current run and unsupported saves cannot resume")
{
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    RUN.phase = RUN_PREP;
    RUN.floor = 13;
    RUN.evs[STAT_HP] = 42;
    u32 seed = RUN.seed;
    EXPECT(!RunStartRegion(RUN_REGION_COUNT));
    EXPECT(!RunStartRegion(255));
    EXPECT_EQ(RUN.seed, seed);
    EXPECT_EQ(RUN.evs[STAT_HP], 42);
    EXPECT_EQ(RUN.floor, 13);
    EXPECT_EQ(RUN.region, RUN_REGION_KANTO);
    EXPECT(RunCanContinue());
    RUN.region = RUN_REGION_COUNT;
    EXPECT(!RunCanContinue());
    RUN.region = 255;
    EXPECT(!RunCanContinue());
    RunContinue();
    EXPECT(!RunCanContinue());
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RUN.evs[STAT_HP], 0);
    EXPECT_EQ(RUN.declinedCount, 0);
}
