#include "global.h"
#include "battle.h"
#include "constants/trainers.h"
#include "constants/songs.h"
#include "move.h"
#include "string_util.h"
#include "trainer_tower.h"
#include "item.h"
#include "item_use.h"
#include "pokemon.h"
#include "party_menu.h"
#include "run_hoenn.h"
#include "test/test.h"
#include "test/battle.h"

_Static_assert(offsetof(struct RunSave, oakTeam) == 32, "Preserve legacy Oak team offset");
_Static_assert(offsetof(struct RunSave, hoenn) == 32, "Hoenn reuses the Oak team storage");

TEST("Hoenn run: seeded stages and doubles replay without duplicates")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    EXPECT(RunIsHoenn());
    EXPECT(!RunIsJohto());
    EXPECT_EQ(RUN.phase, RUN_DRAFT);
    EXPECT_EQ(RUN.floor, 1);
    u32 allBosses = 0, allDoubles = 0;
    for (u32 seed = 0; seed < 128; seed++)
    {
        RunSeedHoennSchedule(seed);
        EXPECT(RunCanContinue());
        EXPECT(!RUN.special || RUN.special >= SPECIAL_JOHTO_END);
        EXPECT_EQ(RunBeastSpecies(), RUN.hoenn.roamerSpecies);
        u32 seen = 0, doubles = 0;
        for (u32 stage = 0; stage < ARRAY_COUNT(RUN.bosses); stage++)
        {
            u32 floor = stage * RUN_STAGE_SIZE + 1;
            u32 id = RunBoss(floor);
            EXPECT(id >= HB_FIRST && id < HB_END);
            EXPECT_EQ(id, RunBoss(floor + 1));
            EXPECT_EQ(id, RunBoss(floor + 2));
            u32 bit = 1u << (id - HB_FIRST);
            EXPECT(!(seen & bit));
            seen |= bit;
            u32 pair = RunHoennDoubleAt(floor) + RunHoennDoubleAt(floor + 1);
            EXPECT(pair <= 1);
            EXPECT(stage || !pair);
            EXPECT(!RunHoennDoubleAt(floor + 2));
            doubles += pair;
        }
        EXPECT_EQ(doubles, HOENN_DOUBLE_COUNT);
        allBosses |= seen;
        allDoubles |= RUN.hoenn.doubleSlots;
        struct RunSave saved = RUN;
        RunSeedHoennSchedule(seed + 1);
        RunSeedHoennSchedule(seed);
        EXPECT_EQ(saved.hoenn.doubleSlots, RUN.hoenn.doubleSlots);
        for (u32 i = 0; i < ARRAY_COUNT(saved.bosses); i++)
            EXPECT_EQ(saved.bosses[i], RUN.bosses[i]);
    }
    EXPECT_EQ(allBosses, (1u << HB_COUNT) - 1);
    EXPECT_EQ(allDoubles, 0xFFFC);
    for (u32 i = RUN_GAUNTLET; i <= RUN_END; i++)
    {
        EXPECT_EQ(RunBoss(i), HG_BRANDON + i - RUN_GAUNTLET);
        EXPECT(!RunHoennDoubleAt(i));
    }
}

TEST("Hoenn run: regional checkpoint preserves wide IDs and isolates Oak's reservoir")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    struct Encounter encounter = {.pool = {SPECIES_LATIOS, SPECIES_RAYQUAZA}};
    RUN.phase = RUN_RECRUIT;
    RUN.floor = 13;
    RUN.hoenn.roamerSpecies = encounter.pool[0];
    RUN.hoenn.roamerSlots = 0x54;
    RUN.hoenn.roamerShiny = TRUE;
    RUN.special = SPECIAL_PEEKO;
    RUN.hoenn.specialStage = 2;
    struct RunSave saved = RUN;
    RunRecordDeclined(3);
    EXPECT_EQ(RUN.declinedCount, 0);
    EXPECT_EQ(RUN.hoenn.doubleSlots, saved.hoenn.doubleSlots);
    EXPECT_EQ(RUN.hoenn.roamerSpecies, SPECIES_LATIOS);
    EXPECT(RunStartRegion(RUN_REGION_JOHTO));
    EXPECT(!RunIsHoenn());
    EXPECT_EQ(RUN.oakTeam[0].personality, 0);
    EXPECT_EQ(RUN.oakTeam[0].ivs, 0);
    EXPECT_EQ(RunBoss(RUN_GAUNTLET), JG_OAK);
    RUN = saved;
    EXPECT(RunCanContinue());
    RunContinue();
    EXPECT_EQ(RUN.floor, 13);
    EXPECT_EQ(RUN.hoenn.roamerSpecies, SPECIES_LATIOS);
    EXPECT_EQ(RUN.hoenn.roamerSlots, 0x54);
    EXPECT(RUN.hoenn.roamerShiny);
    EXPECT_EQ(RUN.hoenn.specialStage, 2);
    EXPECT_EQ(RunBoss(13), saved.bosses[4]);
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RunBoss(RUN_GAUNTLET), PROF_OAK);
    EXPECT(!RunHoennDoubleAt(5));
    RUN.oakTeam[0].personality = 0xFFFFFFFF;
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    EXPECT(RUN.hoenn.roamerSpecies == SPECIES_NONE || RUN.hoenn.roamerSpecies == SPECIES_LATIAS || RUN.hoenn.roamerSpecies == SPECIES_LATIOS);
    EXPECT(RunCanContinue());
}

TEST("Hoenn run: malformed boss and double schedules cannot resume")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    struct RunSave saved = RUN;
    RUN.bosses[0] = RUN.bosses[1];
    EXPECT(!RunCanContinue());
    RUN.bosses[0] = BROCK;
    EXPECT(!RunCanContinue());
    RUN = saved;
    RUN.hoenn.doubleSlots |= 1;
    EXPECT(!RunCanContinue());
    RUN.hoenn.doubleSlots = 0;
    EXPECT(!RunCanContinue());
    RUN.hoenn.doubleSlots = 0x15C;
    EXPECT(!RunCanContinue());
    RUN = saved;
    EXPECT(RunCanContinue());
}

TEST("Hoenn species: only the 202 Emerald entries have ratings and all have favorable natures")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 pools[HOENN_GAUNTLET_ONLY + 1] = {};
    u32 shared = 0, babies = 0;
    const u32 neutral = (1u << NATURE_HARDY) | (1u << NATURE_DOCILE) | (1u << NATURE_SERIOUS)
                      | (1u << NATURE_BASHFUL) | (1u << NATURE_QUIRKY);
    for (u32 s = 1; s <= SPECIES_DEOXYS; s++)
    {
        const struct HoennSpecies *entry = &gHoennSpecies[s];
        if (entry->pool < ARRAY_COUNT(pools))
            pools[entry->pool]++;
        else
            EXPECT(FALSE);
        if (!entry->pool)
        {
            EXPECT_EQ(RunSpeciesPower(s, 70), 0);
            EXPECT_EQ(RunStageAtLevel(s, 70), SPECIES_NONE);
            EXPECT(!RunHoennCanRecruit(s, 100));
            continue;
        }
        EXPECT_EQ(entry->isBaby, s == SPECIES_IGGLYBUFF || s == SPECIES_PICHU
            || s == SPECIES_WYNAUT || s == SPECIES_AZURILL);
        babies += entry->isBaby;
        for (u32 i = 0; i < 12; i++)
        {
            u32 nature = RunFavorableNature(s, 0x0AAAAAAAu + i * 0x15555555u);
            EXPECT(nature < NUM_NATURES && !(neutral & (1u << nature)));
        }
        const u8 *power = entry->power;
        if (s <= SPECIES_CELEBI)
        {
            shared++;
            power = gJohtoSpecies[s].power;
        }
        EXPECT_EQ(RunSpeciesPower(s, 5), power[0]);
        EXPECT_EQ(RunSpeciesPower(s, 20), power[1]);
        EXPECT_EQ(RunSpeciesPower(s, 35), power[2]);
        EXPECT_EQ(RunSpeciesPower(s, 70), power[3]);
        EXPECT_EQ(RunSpeciesPower(s, 100), power[3]);
        EXPECT(power[0] && power[1] && power[2] && power[3]);
    }
    EXPECT_EQ(shared, 67);
    EXPECT_EQ(babies, 4);
    EXPECT_EQ(pools[HOENN_STANDARD], 191);
    EXPECT_EQ(pools[HOENN_EVOLUTION_ONLY], 1);
    EXPECT_EQ(pools[HOENN_ROAMING], 2);
    EXPECT_EQ(pools[HOENN_GAUNTLET_ONLY], 7);
    EXPECT_EQ(pools[HOENN_MYTHICAL], 1);
    EXPECT_EQ(gHoennSpecies[SPECIES_JIRACHI].pool, HOENN_MYTHICAL);
    EXPECT_EQ(gHoennSpecies[SPECIES_LATIAS].pool, HOENN_ROAMING);
    EXPECT_EQ(gHoennSpecies[SPECIES_LATIOS].pool, HOENN_ROAMING);
    EXPECT_EQ(RunSpeciesPower(SPECIES_SALAMENCE, 50), 159);
    EXPECT_EQ(RunSpeciesPower(SPECIES_DEOXYS_SPEED, 70), 145);
    EXPECT_EQ(RunSpeciesPower(SPECIES_CASTFORM_SNOWY, 35), 85);
    EXPECT_EQ(RunSpeciesPower(SPECIES_GALLADE, 70), 0);
    EXPECT(!RunHoennCanRecruit(SPECIES_CASTFORM_RAINY, 70));
    EXPECT(!RunHoennCanRecruit(SPECIES_GALLADE, 70));
}

TEST("Hoenn species: all trainer and boss gates resolve to a valid earlier stage")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 early = 0;
    for (u32 s = 1; s <= SPECIES_DEOXYS; s++)
    {
        const struct HoennSpecies *entry = &gHoennSpecies[s];
        if (entry->pool != HOENN_STANDARD && entry->pool != HOENN_EVOLUTION_ONLY)
        {
            EXPECT_EQ(RunBossStageAtLevel(s, 70), SPECIES_NONE);
            EXPECT(!RunHoennCanRecruit(s, 70));
            continue;
        }
        early += RunHoennCanRecruit(s, 5);
        EXPECT(entry->bossLevel <= entry->level);
        EXPECT_EQ(RunHoennCanRecruit(s, entry->level), s != SPECIES_SHEDINJA);
        EXPECT(!RunHoennCanRecruit(s, entry->level - 1));
        EXPECT_EQ(RunStageAtLevel(s, entry->level), s);
        EXPECT_EQ(RunBossStageAtLevel(s, entry->bossLevel), s);
        EXPECT_EQ(RunStageAtLevel(s, entry->level + 1), s);
        EXPECT_EQ(RunBossStageAtLevel(s, entry->bossLevel + 1), s);
        if (entry->previous)
        {
            EXPECT_EQ(RunStageAtLevel(s, entry->level - 1), entry->previous);
            // Both Seadra and boss Kingdra unlock at 32. At 31, only Horsea is legal.
            u32 earlier = s == SPECIES_KINGDRA ? SPECIES_HORSEA : entry->previous;
            EXPECT_EQ(RunBossStageAtLevel(s, entry->bossLevel - 1), earlier);
            EXPECT_EQ(RunStageAtLevel(s, 1), RunStageAtLevel(entry->previous, 1));
        }
    }
    EXPECT_EQ(early, 95);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_KINGDRA, 32), SPECIES_KINGDRA);
    EXPECT_EQ(RunStageAtLevel(SPECIES_KINGDRA, 32), SPECIES_SEADRA);
    EXPECT_EQ(RunStageAtLevel(SPECIES_SALAMENCE, 49), SPECIES_SHELGON);
    EXPECT_EQ(RunStageAtLevel(SPECIES_METAGROSS, 5), SPECIES_BELDUM);
    EXPECT_EQ(RunStageAtLevel(SPECIES_GOREBYSS, 32), SPECIES_CLAMPERL);
    EXPECT_EQ(RunStageAtLevel(SPECIES_HUNTAIL, 32), SPECIES_HUNTAIL);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_MILOTIC, 32), SPECIES_MILOTIC);
    EXPECT_EQ(RunStageAtLevel(SPECIES_MILOTIC, 32), SPECIES_FEEBAS);
    EXPECT_EQ(RunStageAtLevel(SPECIES_SHEDINJA, 19), SPECIES_NINCADA);
    EXPECT_EQ(RunBossStageAtLevel(SPECIES_SHEDINJA, 20), SPECIES_SHEDINJA);
    EXPECT(!RunHoennCanRecruit(SPECIES_SHEDINJA, 100));
}

TEST("Hoenn species: baby ancestors and regional limits stay local")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    EXPECT_EQ(RunStageAtLevel(SPECIES_WOBBUFFET, 5), SPECIES_WYNAUT);
    EXPECT_EQ(RunStageAtLevel(SPECIES_AZUMARILL, 5), SPECIES_AZURILL);
    EXPECT_EQ(RunSpeciesPower(SPECIES_CHARIZARD, 70), 0);
    EXPECT(RunStartRegion(RUN_REGION_JOHTO));
    EXPECT_EQ(RunStageAtLevel(SPECIES_WOBBUFFET, 5), SPECIES_WOBBUFFET);
    EXPECT_EQ(RunStageAtLevel(SPECIES_AZUMARILL, 5), SPECIES_MARILL);
    EXPECT_EQ(RunSpeciesPower(SPECIES_METAGROSS, 70), 0);
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RunStageAtLevel(SPECIES_PIKACHU, 5), SPECIES_PIKACHU);
    EXPECT_EQ(RunSpeciesPower(SPECIES_TREECKO, 70), 0);
}

TEST("Hoenn species: standard offers respect species eligibility and baby guarantees")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 babies = 0, highIds = 0;
    for (u32 seed = 0; seed < 96; seed++)
    {
        RUN.seed = seed;
        RUN.floor = seed % 2 ? 1 : 24;
        RUN.phase = seed % 2 ? RUN_DRAFT : RUN_RECRUIT;
        RunGenerateOffers();
        for (u32 i = 0; i < ARRAY_COUNT(gRunOffers); i++)
        {
            struct Pokemon *mon = &gRunOffers[i];
            u32 s = GetMonData(mon, MON_DATA_SPECIES);
            EXPECT(s == SPECIES_JIRACHI || RunHoennCanRecruit(s, RunLevel(RUN.floor)));
            highIds += s > 255;
            for (u32 j = 0; j < i; j++)
                EXPECT(s != GetMonData(&gRunOffers[j], MON_DATA_SPECIES));
            if (gHoennSpecies[s].isBaby)
            {
                babies++;
                for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
                    EXPECT(GetMonData(mon, f) >= 24);
            }
        }
    }
    EXPECT(babies && highIds);
}

TEST("Hoenn: Emerald abilities and moves cover the regional dex and alternate forms")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 count = 0;
    for (u32 s = 1; s <= SPECIES_DEOXYS_SPEED; s++)
    {
        if (!RunHoennBaseSpecies(s))
            continue;
        count++;
        EXPECT(GetSpeciesAbility(s, 0) != ABILITY_NONE);
        EXPECT(GetSpeciesAbility(s, 0) < ABILITIES_COUNT_GEN3);
        EXPECT(GetSpeciesAbility(s, 1) < ABILITIES_COUNT_GEN3);
        EXPECT_EQ(GetSpeciesAbility(s, 2), ABILITY_NONE);
        const struct LevelUpMove *level = GetSpeciesLevelUpLearnset(s);
        EXPECT(level->move != LEVEL_UP_MOVE_END);
        u32 last = 0;
        for (; level->move != LEVEL_UP_MOVE_END; level++)
        {
            EXPECT(level->level >= last && level->level <= MAX_LEVEL);
            EXPECT(level->move && level->move < MOVES_COUNT_GEN3);
            last = level->level;
        }
        const u16 *pools[] = {GetSpeciesTeachableLearnset(s), GetSpeciesEggMoves(s), RunHoennMoves(s)->tutors};
        for (u32 i = 0; i < ARRAY_COUNT(pools); i++)
            for (const u16 *m = pools[i]; *m != MOVE_UNAVAILABLE; m++)
                EXPECT(*m && *m < MOVES_COUNT_GEN3);
    }
    EXPECT_EQ(count, 208);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_CASTFORM_RAINY, 0), ABILITY_FORECAST);
    EXPECT(GetSpeciesLevelUpLearnset(SPECIES_CASTFORM_SUNNY) == GetSpeciesLevelUpLearnset(SPECIES_CASTFORM));
    EXPECT_EQ(GetSpeciesAbility(SPECIES_DEOXYS_SPEED, 0), ABILITY_PRESSURE);
    EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_DEOXYS)[4].move, MOVE_KNOCK_OFF);
    EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_DEOXYS_ATTACK)[7].move, MOVE_SUPERPOWER);
    EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_DEOXYS_DEFENSE)[5].move, MOVE_SPIKES);
    EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_DEOXYS_SPEED)[11].move, MOVE_EXTREME_SPEED);
    EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_CHIKORITA)->move, LEVEL_UP_MOVE_END);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_RHYHORN, 1), ABILITY_LIGHTNING_ROD);
    RUN.region = RUN_REGION_JOHTO;
    EXPECT_EQ(GetSpeciesAbility(SPECIES_RHYHORN, 1), ABILITY_NONE);
    RUN.region = RUN_REGION_KANTO;
    EXPECT_EQ(GetSpeciesAbility(SPECIES_RHYHORN, 1), ABILITY_NONE);
}

static bool32 HasHoennLesson(const struct RunTutorList *list, u32 move, u32 source)
{
    for (u32 i = 0; i < list->count; i++)
        if (list->moves[i] == move)
            return list->sources[i] == source;
    return FALSE;
}

TEST("Hoenn: tutor offers prior levels, eggs, Emerald tutors and six compatible HMs")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    TEAM_SIZE = 1;
    RUN.phase = RUN_TUTOR;
    struct RunTutorList list;
    CreateMon(&TEAM[0], SPECIES_SWAMPERT, 40, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&TEAM[0], &list);
    EXPECT(HasHoennLesson(&list, MOVE_MIRROR_COAT, TUTOR_EGG));
    EXPECT(HasHoennLesson(&list, MOVE_ICE_PUNCH, TUTOR_NPC));
    EXPECT(HasHoennLesson(&list, MOVE_DIVE, TUTOR_NPC));
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_HM08), MOVE_DIVE);
    EXPECT(CanLearnTeachableMove(SPECIES_SWAMPERT, MOVE_SURF));
    EXPECT(CanLearnTeachableMove(SPECIES_SWAMPERT, MOVE_WATERFALL));
    EXPECT(CanLearnTeachableMove(SPECIES_SWAMPERT, MOVE_ICE_BEAM));
    EXPECT(!CanLearnTeachableMove(SPECIES_BELDUM, MOVE_EARTHQUAKE));
    EXPECT(!RunTeachMove(0, MOVE_SURF, 0));
    EXPECT(!RunTeachMove(0, MOVE_WATERFALL, 0));
    EXPECT(!RunTeachMove(0, MOVE_ICE_BEAM, 0));
    EXPECT(RunTeachMove(0, MOVE_ICE_PUNCH, 0));
    EXPECT(!RunTeachMove(0, MOVE_MIRROR_COAT, 1));
    RUN.phase = RUN_TUTOR;
    CreateMon(&TEAM[0], SPECIES_BRELOOM, 53, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT(!RunTeachMove(0, MOVE_SPORE, 0));
    CreateMon(&TEAM[0], SPECIES_BRELOOM, 54, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT(RunTeachMove(0, MOVE_SPORE, 0));
    CreateMon(&TEAM[0], SPECIES_GOREBYSS, 60, 1, OTID_STRUCT_PLAYER_ID);
    RunTutorMoves(&TEAM[0], &list);
    EXPECT(!HasHoennLesson(&list, MOVE_CRUNCH, TUTOR_LEVEL));
}

TEST("Hoenn: generated Pokemon use personality for dual abilities and exclude later abilities")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    struct Pokemon mon;
    for (u32 pid = 2; pid <= 3; pid++)
    {
        CreateMon(&mon, SPECIES_ELECTRIKE, 15, pid, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonAbility(&mon), pid & 1 ? ABILITY_LIGHTNING_ROD : ABILITY_STATIC);
        CreateMon(&mon, SPECIES_POOCHYENA, 15, pid, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_RUN_AWAY);
    }
}

static u32 HoennTarget(struct Pokemon *mon, u32 item)
{
    bool32 cancel = TRUE;
    return GetEvolutionTargetSpecies(mon, item ? EVO_MODE_ITEM_USE : EVO_MODE_NORMAL, item, NULL, &cancel, CHECK_EVO);
}

TEST("Hoenn evolutions: only Emerald branches exist, with exact level and usable item triggers")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 levels = 0, items = 0;
    struct Pokemon mon;
    for (u32 s = 1; s <= SPECIES_DEOXYS; s++)
    {
        for (const struct Evolution *e = GetSpeciesEvolutions(s); e && e->method != EVOLUTIONS_END; e++)
        {
            EXPECT_EQ(RunHoennBaseSpecies(e->targetSpecies), e->targetSpecies);
            EXPECT_EQ(gHoennSpecies[e->targetSpecies].previous, s);
            EXPECT(e->method == EVO_LEVEL || e->method == EVO_ITEM);
            if (e->method == EVO_ITEM)
            {
                items++;
                CreateMon(&mon, s, 5, 1, OTID_STRUCT_PLAYER_ID);
                EXPECT_EQ(HoennTarget(&mon, e->param), e->targetSpecies);
                EXPECT(GetItemFieldFunc(e->param) == ItemUseOutOfBattle_EvolutionStone);
                EXPECT(GetItemEffect(e->param) != NULL);
                EXPECT(RunPrice(e->param));
            }
            else
            {
                levels++;
                u32 pid = e->targetSpecies == SPECIES_SILCOON ? 5 << 16 : 1;
                CreateMon(&mon, s, e->param - 1, pid, OTID_STRUCT_PLAYER_ID);
                EXPECT_EQ(HoennTarget(&mon, ITEM_NONE), SPECIES_NONE);
                CreateMon(&mon, s, e->param, pid, OTID_STRUCT_PLAYER_ID);
                EXPECT_EQ(HoennTarget(&mon, ITEM_NONE), e->targetSpecies);
            }
        }
    }
    EXPECT_EQ(levels, 76);
    EXPECT_EQ(items, 16);
    CreateMon(&mon, SPECIES_CLAMPERL, 5, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(HoennTarget(&mon, ITEM_DEEP_SEA_TOOTH), SPECIES_HUNTAIL);
    EXPECT_EQ(HoennTarget(&mon, ITEM_DEEP_SEA_SCALE), SPECIES_GOREBYSS);
    EXPECT_EQ(HoennTarget(&mon, ITEM_LINKING_CORD), SPECIES_NONE);
    CreateMon(&mon, SPECIES_FEEBAS, 50, 1, OTID_STRUCT_PLAYER_ID);
    u32 beauty = 255;
    SetMonData(&mon, MON_DATA_BEAUTY, &beauty);
    EXPECT_EQ(HoennTarget(&mon, ITEM_NONE), SPECIES_NONE);
    EXPECT_EQ(HoennTarget(&mon, ITEM_WATER_STONE), SPECIES_MILOTIC);
    EXPECT_EQ(RunPrice(ITEM_DEEP_SEA_TOOTH), 3000);
    EXPECT_EQ(RunPrice(ITEM_DRAGON_SCALE), 3000);
    EXPECT(RunStartRegion(RUN_REGION_JOHTO));
    EXPECT_EQ(RunPrice(ITEM_DEEP_SEA_TOOTH), 0);
    EXPECT_EQ(HoennTarget(&mon, ITEM_WATER_STONE), SPECIES_NONE);
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    EXPECT_EQ(RunPrice(ITEM_DEEP_SEA_SCALE), 0);
    EXPECT_EQ(RunPrice(ITEM_DRAGON_SCALE), 0);
}

TEST("Hoenn evolutions: friendship requires a boss victory at the qualifying stage")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    const u16 paths[][2] = {
        {SPECIES_AZURILL, SPECIES_MARILL}, {SPECIES_GOLBAT, SPECIES_CROBAT},
        {SPECIES_PICHU, SPECIES_PIKACHU}, {SPECIES_IGGLYBUFF, SPECIES_JIGGLYPUFF},
    };
    struct Pokemon mon;
    for (u32 i = 0; i < ARRAY_COUNT(paths); i++)
    {
        u32 s = paths[i][0], maxFriendship = 255;
        CreateMon(&mon, s, 50, 1, OTID_STRUCT_PLAYER_ID);
        SetMonData(&mon, MON_DATA_FRIENDSHIP, &maxFriendship);
        EXPECT_EQ(HoennTarget(&mon, ITEM_NONE), SPECIES_NONE);
        EXPECT_EQ(RunHoennBossEvolution(s, 2), SPECIES_NONE);
        EXPECT_EQ(RunHoennBossEvolution(s, 3), paths[i][1]);
        EXPECT_EQ(RunHoennBossEvolution(s, 25), paths[i][1]);
        EXPECT_EQ(RunHoennBossEvolution(s, 29), paths[i][1]);
        EXPECT_EQ(RunHoennBossEvolution(s, 30), SPECIES_NONE);
    }
    EXPECT_EQ(RunHoennBossEvolution(SPECIES_ZUBAT, 3), SPECIES_NONE);
    EXPECT_EQ(RunHoennBossEvolution(SPECIES_TOGEPI, 3), SPECIES_NONE);
}

TEST("Hoenn evolutions: a Nincada faint survives revival and qualifies on the same payout in a full party")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_READY;
    TEAM_SIZE = PARTY_SIZE;
    for (u32 i = 0; i < TEAM_SIZE; i++)
        CreateMon(&TEAM[i], SPECIES_NINCADA, i ? 20 : 19, 1, OTID_STRUCT_PLAYER_ID);
    struct Pokemon *mon = &TEAM[0];
    u32 hp = 0;
    SetMonData(mon, MON_DATA_HP, &hp);
    AdjustFriendship(mon, FRIENDSHIP_EVENT_FAINT_SMALL);
    EXPECT_EQ(RunHoennShedinjaTarget(0), SPECIES_NONE);
    hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[SPECIES_NINCADA].growthRate][20]);
    CalculateMonStats(mon);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 20);
    EXPECT_EQ(RunHoennShedinjaTarget(0), SPECIES_SHEDINJA);
    EXPECT_EQ(RunHoennShedinjaTarget(1), SPECIES_NONE);
    EXPECT_EQ(HoennTarget(&TEAM[1], ITEM_NONE), SPECIES_NINJASK);
    EXPECT(!RunHoennCanRecruit(SPECIES_SHEDINJA, MAX_LEVEL));
    u32 stone = ITEM_EVERSTONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &stone);
    EXPECT_EQ(RunHoennShedinjaTarget(0), SPECIES_NONE);
    RUN.phase = RUN_WILD;
    AdjustFriendship(&TEAM[5], FRIENDSHIP_EVENT_FAINT_LARGE);
    EXPECT_EQ(RunHoennShedinjaTarget(5), SPECIES_SHEDINJA);
    EXPECT_EQ(TEAM_SIZE, PARTY_SIZE);
}

static void SetDoubleParties(void)
{
    TEAM_SIZE = gPartiesCount[B_TRAINER_OPPONENT_A] = 2;
    CreateMonWithIVs(&TEAM[0], SPECIES_MUDKIP, 25, 1, OTID_STRUCT_PLAYER_ID, 24);
    CreateMonWithIVs(&TEAM[1], SPECIES_TORCHIC, 25, 2, OTID_STRUCT_PLAYER_ID, 24);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_ARON, 22, 3, OTID_STRUCT_PLAYER_ID, 24);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][1], SPECIES_SHROOMISH, 22, 4, OTID_STRUCT_PLAYER_ID, 24);
}

TEST("Hoenn doubles: trainer schedule, paired bosses and weather finale use shared parties")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    RUN.phase = RUN_READY;
    const u32 single = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    EXPECT(!RunHoennScheduledDouble(0));
    EXPECT(!RunHoennScheduledDouble(RUN_END + 1));
    for (u32 seed = 0; seed < 32; seed++)
    {
        RunSeedHoennSchedule(seed);
        u32 trainerDoubles = 0;
        for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
        {
            u32 id = RunBoss(RUN.floor);
            bool32 trainer = RUN.floor < RUN_GAUNTLET && RUN.floor % 3;
            bool32 paired = trainer ? RunHoennDoubleAt(RUN.floor)
                : id == HB_TATE_LIZA || id == HB_MAGMA_ADMINS || id == HB_AQUA_ADMINS || id == HG_WEATHER;
            EXPECT_EQ(RunHoennDoubleNext(), paired);
            EXPECT_EQ(RunTrainerBattleFlags(), single | (paired ? BATTLE_TYPE_DOUBLE : 0));
            trainerDoubles += trainer && paired;
        }
        EXPECT_EQ(trainerDoubles, 5);
    }
    RUN.floor = 3;
    for (u32 id = HB_FIRST; id < HB_END; id++)
    {
        RUN.bosses[0] = id;
        EXPECT_EQ(RunHoennDoubleNext(), id == HB_TATE_LIZA || id == HB_MAGMA_ADMINS || id == HB_AQUA_ADMINS);
    }
    RUN.floor = 28;
    EXPECT(RunHoennDoubleNext());
    RUN.floor = 29;
    EXPECT_EQ(RunTrainerBattleFlags(), single);
}

TEST("Hoenn doubles: wild slots stay single, party fallback never redraws a scheduled battle")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RunSeedHoennSchedule(42);
    SetDoubleParties();
    RUN.phase = RUN_READY;
    for (RUN.floor = 4; RUN.floor < RUN_GAUNTLET && !RunHoennDoubleAt(RUN.floor); RUN.floor++)
        ;
    EXPECT(RunHoennDoubleNext());
    struct RunSave saved = RUN;
    RUN.phase = RUN_WILD;
    EXPECT(!RunHoennDoubleNext());
    RUN.phase = RUN_WILD_RECRUIT;
    EXPECT(!RunHoennDoubleNext());
    RUN = saved;
    RunContinue();
    EXPECT(RunHoennDoubleNext());
    TEAM_SIZE = 1;
    EXPECT(!RunHoennDoubleNext());
    TEAM_SIZE = 2;
    u32 egg = TRUE, zero = 0;
    SetMonData(&TEAM[1], MON_DATA_IS_EGG, &egg);
    EXPECT(!RunHoennDoubleNext());
    SetMonData(&TEAM[1], MON_DATA_IS_EGG, &zero);
    SetMonData(&TEAM[1], MON_DATA_HP, &zero);
    EXPECT(!RunHoennDoubleNext());
    TEAM_SIZE = 3;
    CreateMonWithIVs(&TEAM[2], SPECIES_TREECKO, 20, 7, OTID_STRUCT_PLAYER_ID, 22);
    EXPECT(RunHoennDoubleNext());
    gPartiesCount[B_TRAINER_OPPONENT_A] = 1;
    EXPECT(!(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE));
    gPartiesCount[B_TRAINER_OPPONENT_A] = 2;
    EXPECT(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE);
    EXPECT_EQ(RUN.hoenn.doubleSlots, saved.hoenn.doubleSlots);
    EXPECT_EQ(RUN.seed, saved.seed);
    for (u32 region = RUN_REGION_KANTO; region <= RUN_REGION_JOHTO; region++)
    {
        EXPECT(RunStartRegion(region));
        SetDoubleParties();
        RUN.phase = RUN_READY;
        for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
            EXPECT_EQ(RunTrainerBattleFlags(), BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER);
    }
}

TEST("Hoenn trainers: independent bags yield eleven singles and five pairs without repeats")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    bool8 covered[HT_COUNT] = {};
    for (u32 seed = 0; seed < 32; seed++)
    {
        RunSeedHoennSchedule(seed);
        bool8 seen[HT_COUNT] = {};
        u32 singles = 0, doubles = 0;
        for (u32 floor = 1; floor <= RUN_END; floor++)
        {
            u32 id = RunHoennTrainerAt(floor);
            if (floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0)
            {
                EXPECT_EQ(id, HT_COUNT);
                continue;
            }
            EXPECT(id < HT_COUNT && !seen[id]);
            seen[id] = covered[id] = TRUE;
            EXPECT_EQ(id >= HOENN_SINGLES, RunHoennDoubleAt(floor));
            if (id >= HOENN_SINGLES)
                doubles++;
            else
                singles++;
        }
        EXPECT_EQ(singles, 11);
        EXPECT_EQ(doubles, 5);
    }
    for (u32 i = 0; i < HT_COUNT; i++)
        EXPECT(covered[i]);
}

TEST("Hoenn trainers: weighted family pools cover the whole standard dex")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    bool8 covered[SPECIES_DEOXYS + 1] = {};
    u8 stats[NUM_STATS] = {};
    for (u32 id = 0; id < HT_COUNT; id++)
    {
        const struct HoennTrainer *p = &gHoennTrainers[id];
        EXPECT(p->stat < NUM_STATS);
        stats[p->stat]++;
        EXPECT(p->trainerClass < TRAINER_CLASS_COUNT);
        for (u32 i = 0; i < ARRAY_COUNT(p->variants); i++)
        {
            EXPECT(p->variants[i].portrait && p->variants[i].portrait < TRAINER_PIC_COUNT);
            EXPECT(StringLength(p->variants[i].name) <= TRAINER_NAME_LENGTH);
        }
        u32 total = 0;
        for (u32 i = 0; i < ARRAY_COUNT(p->families); i++)
        {
            u32 s = p->families[i].species;
            if (!s)
                break;
            EXPECT(p->families[i].weight);
            if (id >= HOENN_SINGLES)
                EXPECT_EQ(p->families[i].weight, p->families[i ^ 1].weight);
            total += p->families[i].weight;
            EXPECT(s <= SPECIES_DEOXYS);
            if (s > SPECIES_DEOXYS) continue;
            EXPECT(gHoennSpecies[s].pool == HOENN_STANDARD || s == SPECIES_SHEDINJA);
            for (; s; s = gHoennSpecies[s].previous)
                covered[s] = TRUE;
        }
        EXPECT_EQ(total, id < HOENN_SINGLES ? 100 : 200);
    }
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT(stats[i] == 6 || stats[i] == 7);
    for (u32 s = 1; s <= SPECIES_DEOXYS; s++)
        EXPECT_EQ(covered[s], gHoennSpecies[s].pool == HOENN_STANDARD || s == SPECIES_SHEDINJA);
}

static bool32 HoennNaturalMove(u32 species, u32 level, u32 move)
{
    for (u32 s = species; s; s = gHoennSpecies[s].previous)
        for (const struct LevelUpMove *m = GetSpeciesLevelUpLearnset(s); m->move != LEVEL_UP_MOVE_END && m->level <= level; m++)
            if (m->move == move)
                return TRUE;
    return FALSE;
}

TEST("Hoenn trainers: each profile generates legal teams, paired leads and normal rewards")
{
    u32 id = 0;
    for (u32 i = 0; i < HT_COUNT; i++) PARAMETRIZE { id = i; }
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_READY;
    SetDoubleParties();
    const struct HoennTrainer *profile = &gHoennTrainers[id];
    bool32 pair = id >= HOENN_SINGLES;
    const u8 floors[] = {pair ? 4 : 1, 13, 23};
    for (u32 f = 0; f < ARRAY_COUNT(floors); f++)
    {
        RUN.floor = floors[f];
        for (u32 seed = 0; seed < 1024; seed++)
        {
            RunSeedHoennSchedule(seed);
            if (RunHoennTrainerAt(RUN.floor) == id)
                break;
        }
        EXPECT_EQ(RunHoennTrainerAt(RUN.floor), id);
        RunGenerateEnemy();
        EXPECT_EQ(gRunOpponent, HOENN_TRAINER_BASE + id);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), profile->trainerClass);
        EXPECT(gRunTrainer < 2);
        EXPECT_EQ(RunPortrait(gRunOpponent, gRunTrainer), profile->variants[gRunTrainer].portrait);
        u8 name[32];
        GetTrainerTowerOpponentName(name);
        EXPECT_EQ(StringCompare(name, profile->variants[gRunTrainer].name), 0);
        struct RunRewards rewards = RunCalculateRewards((struct RunBonuses){});
        EXPECT_EQ(rewards.evGain, 14);
        EXPECT_EQ(rewards.stat, profile->stat);
        EXPECT_EQ(rewards.baseMoney, 600 + RUN.floor * 70);
        EXPECT_EQ(!!(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE), pair);
        u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
        EXPECT(count >= 1 + pair && count <= PARTY_SIZE);
        struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
        bool32 attack = FALSE;
        u32 first = 0;
        for (u32 i = 0; i < count; i++)
        {
            u32 s = GetMonData(&party[i], MON_DATA_SPECIES);
            u32 level = GetMonData(&party[i], MON_DATA_LEVEL);
            EXPECT(s && RunHoennBaseSpecies(s) == s);
            EXPECT_EQ(RunStageAtLevel(s, level), s);
            EXPECT(s != SPECIES_SHEDINJA || (RUN.floor >= 7 && level >= 20));
            EXPECT(level <= RunLevel(RUN.floor) && level + 2 >= RunLevel(RUN.floor));
            EXPECT(GetMonData(&party[i], MON_DATA_MOVE1));
            bool32 match = FALSE;
            for (u32 j = 0; j < ARRAY_COUNT(profile->families); j++)
                for (u32 k = profile->families[j].species; k; k = gHoennSpecies[k].previous)
                    if (s == k && (!pair || i > 1 || (!i ? j % 2 == 0 : j == first + 1)))
                    {
                        match = TRUE;
                        if (!i)
                            first = j;
                    }
            EXPECT(match);
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
            {
                u32 move = GetMonData(&party[i], MON_DATA_MOVE1 + j);
                if (!move)
                    continue;
                EXPECT(HoennNaturalMove(s, level, move));
                attack |= GetMovePower(move) || move == MOVE_COUNTER || move == MOVE_HIDDEN_POWER;
            }
        }
        EXPECT(attack);
        u32 personality = GetMonData(party, MON_DATA_PERSONALITY);
        RunGenerateEnemy();
        EXPECT_EQ(GetMonData(party, MON_DATA_PERSONALITY), personality);
        EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], count);
    }
}

TEST("Hoenn bosses: rewards, battle names and paired portraits")
{
    static const u16 rewards[] = {
        ITEM_TM39, ITEM_TM08, ITEM_TM24, ITEM_TM50, ITEM_TM42, ITEM_TM40, ITEM_TM04, ITEM_HM03,
        ITEM_TM31, ITEM_TM30, ITEM_TM13, ITEM_TM02, ITEM_TM26, ITEM_HM07, ITEM_TM35, ITEM_TM36,
        ITEM_FULL_RESTORE, ITEM_TM29, ITEM_MACHO_BRACE, ITEM_TM27,
    };
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_READY;
    EXPECT_EQ(ARRAY_COUNT(rewards), HB_COUNT);
    for (u32 i = 0; i < HB_COUNT; i++)
    {
        u32 id = gRunOpponent = HB_FIRST + i;
        EXPECT_EQ(gRunOpponents[id].item, rewards[i]);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), RunHoennBossClass(id));
        EXPECT_EQ(RunPortrait(id, 0), gRunOpponents[id].trainer);
        EXPECT(gRunOpponents[id].trainer && gRunOpponents[id].trainer < TRAINER_PIC_COUNT);
        u8 name[32];
        GetTrainerTowerOpponentName(name);
        EXPECT(StringLength(name) && StringLength(name) <= TRAINER_NAME_LENGTH);
    }
    EXPECT_EQ(RunBossPartnerPortrait(HB_MAGMA_ADMINS), TRAINER_PIC_RUN_COURTNEY);
    EXPECT_EQ(RunBossPartnerPortrait(HB_AQUA_ADMINS), TRAINER_PIC_AQUA_ADMIN_F);
    EXPECT_EQ(RunBossPartnerPortrait(HB_TATE_LIZA), TRAINER_PIC_NONE);
    EXPECT_EQ(RunWinstratePortrait(SPECIES_MARILL), TRAINER_PIC_LASS);
    EXPECT_EQ(RunWinstratePortrait(SPECIES_MEDICHAM), TRAINER_PIC_EXPERT_F);
}

static bool32 SameBossRecruit(struct Pokemon *offer, struct Pokemon *enemy)
{
    static const u32 fields[] = {
        MON_DATA_SPECIES, MON_DATA_PERSONALITY, MON_DATA_IS_SHINY, MON_DATA_IVS,
        MON_DATA_LEVEL, MON_DATA_HELD_ITEM, MON_DATA_ABILITY_NUM, MON_DATA_HIDDEN_NATURE,
        MON_DATA_MOVE1, MON_DATA_MOVE2, MON_DATA_MOVE3, MON_DATA_MOVE4,
        MON_DATA_PP1, MON_DATA_PP2, MON_DATA_PP3, MON_DATA_PP4,
    };
    for (u32 i = 0; i < ARRAY_COUNT(fields); i++)
        if (GetMonData(offer, fields[i]) != GetMonData(enemy, fields[i]))
            return FALSE;
    return TRUE;
}

TEST("Hoenn bosses: all twenty fights scale and replay exact recruits at every stage")
{
    u32 id = 0, floor = 0;
    for (u32 i = HB_FIRST; i < HB_END; i++)
        for (u32 f = RUN_STAGE_SIZE; f < RUN_GAUNTLET; f += RUN_STAGE_SIZE)
            PARAMETRIZE { id = i; floor = f; }
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    RUN.phase = RUN_READY;
    RUN.floor = floor;
    RUN.seed = id * 0x41C64E6D + floor;
    RUN.bosses[floor / RUN_STAGE_SIZE - 1] = id;
    RunGenerateEnemy();
    EXPECT_EQ(gRunOpponent, id);
    bool32 pair = id == HB_MAGMA_ADMINS || id == HB_AQUA_ADMINS || id == HB_TATE_LIZA;
    EXPECT_EQ(!!(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE), pair);
    struct RunRewards rewards = RunCalculateRewards((struct RunBonuses){});
    EXPECT_EQ(rewards.baseMoney, 2 * (600 + floor * 70));
    EXPECT_EQ(rewards.evGain, 20);
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
    EXPECT(count >= 2 && count <= PARTY_SIZE);
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &party[i];
        u32 s = GetMonData(mon, MON_DATA_SPECIES);
        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        EXPECT(s && s == RunBossStageAtLevel(s, level));
        EXPECT(level >= RunLevel(floor) && level <= RunLevel(floor) + 2);
        EXPECT(s != SPECIES_SHEDINJA || (id == HB_PHOEBE && floor >= 9 && level >= 20 && i >= 2));
        if (!i && id == HB_MAY)
        {
            u32 family = RunStageAtLevel(s, 1);
            EXPECT(family == SPECIES_TREECKO || family == SPECIES_TORCHIC || family == SPECIES_MUDKIP);
        }
        else if (!i || (pair && i == 1))
            EXPECT_EQ(s, RunBossStageAtLevel(gRunOpponents[id].pool[i], level));
        EXPECT(GetMonData(mon, MON_DATA_MOVE1));
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
        {
            u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
            if (!move)
                continue;
            EXPECT(move < MOVES_COUNT_GEN3);
            EXPECT(CanLearnTeachableMove(s, move) || HoennNaturalMove(s, level, move));
            for (u32 k = 0; k < j; k++)
                EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + k));
        }
    }
    RUN.phase = RUN_RECRUIT;
    RUN.floor++;
    RunGenerateOffers();
    EXPECT(SameBossRecruit(&gRunOffers[0], &party[0]));
    bool32 found = FALSE;
    for (u32 i = 1; i < count; i++)
        found |= SameBossRecruit(&gRunOffers[1], &party[i]);
    EXPECT(found);
    for (u32 i = 0; i < 3; i++)
    {
        u32 s = GetMonData(&gRunOffers[i], MON_DATA_SPECIES);
        EXPECT(s && RunHoennBaseSpecies(s) && s != SPECIES_SHEDINJA);
        if (id == HB_KECLEON)
            EXPECT_EQ(s, SPECIES_KECLEON);
        else
            for (u32 j = 0; j < i; j++)
                EXPECT(RunStageAtLevel(s, 1) != RunStageAtLevel(GetMonData(&gRunOffers[j], MON_DATA_SPECIES), 1));
        if (i == 2)
            EXPECT(RunHoennCanRecruit(s, RunLevel(RUN.floor)));
    }
}

TEST("Hoenn bosses: signature power gates and enemy-only Shedinja")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_READY;
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    for (u32 i = 0; i < 2; i++)
    {
        RUN.floor = i ? 18 : 3;
        RUN.bosses[RUN.floor / RUN_STAGE_SIZE - 1] = HB_FLANNERY;
        RunGenerateEnemy();
        if (i)
            EXPECT_EQ(GetMonData(party, MON_DATA_MOVE1), MOVE_OVERHEAT);
        else
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
                EXPECT(GetMonData(party, MON_DATA_MOVE1 + j) != MOVE_OVERHEAT);
    }
    RUN.bosses[7] = HB_PHOEBE;
    bool32 seen = FALSE;
    for (u32 seed = 0; seed < 100 && !seen; seed++)
    {
        RUN.floor = 24;
        RUN.seed = seed;
        RunGenerateEnemy();
        for (u32 i = 2; i < gPartiesCount[B_TRAINER_OPPONENT_A]; i++)
            seen |= GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_SHEDINJA;
    }
    EXPECT(seen);
    RUN.phase = RUN_RECRUIT;
    RUN.floor++;
    RunGenerateOffers();
    for (u32 i = 0; i < 3; i++)
        EXPECT(GetMonData(&gRunOffers[i], MON_DATA_SPECIES) != SPECIES_SHEDINJA);
}

static bool32 HoennLegalMove(u32 species, u32 level, u32 move)
{
    const struct HoennMoves *pool = RunHoennMoves(species);
    for (const struct LevelUpMove *m = pool->levels; m->move != LEVEL_UP_MOVE_END && m->level <= level; m++)
        if (m->move == move)
            return TRUE;
    const u16 *lists[] = {pool->machines, pool->eggs, pool->tutors};
    for (u32 i = 0; i < ARRAY_COUNT(lists); i++)
        for (const u16 *m = lists[i]; *m != MOVE_UNAVAILABLE; m++)
            if (*m == move)
                return TRUE;
    return FALSE;
}

TEST("Hoenn finale: all six fights replay legal teams, rewards, portraits and terrain")
{
    static const u8 sizes[] = {3, 6, 4, 2, 6, 1};
    static const u8 levels[] = {64, 63, 65, 72, 69, 100};
    static const u16 aces[] = {0, SPECIES_MILOTIC, SPECIES_DEOXYS_ATTACK, SPECIES_GROUDON, SPECIES_METAGROSS, SPECIES_RAYQUAZA};
    static const u8 environments[] = {BATTLE_ENVIRONMENT_MOUNTAIN, BATTLE_ENVIRONMENT_CHAMPION,
        BATTLE_ENVIRONMENT_PLAIN, BATTLE_ENVIRONMENT_WATER, BATTLE_ENVIRONMENT_CAVE, BATTLE_ENVIRONMENT_RAYQUAZA};
    static const u16 items[] = {ITEM_FULL_RESTORE, ITEM_MAX_REVIVE, ITEM_FULL_RESTORE, ITEM_MAX_REVIVE, ITEM_MAX_REVIVE, ITEM_MASTER_BALL};
    u32 index = 0;
    for (u32 i = 0; i < ARRAY_COUNT(sizes); i++) PARAMETRIZE { index = i; }
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    RUN.phase = RUN_READY;
    RUN.floor = RUN_GAUNTLET + index;
    u32 id = HG_BRANDON + index;
    u32 flags = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    EXPECT_EQ(RunBattleEnvironment(), environments[index]);
    gBattleTypeFlags = flags;
    EXPECT_EQ(gRunOpponents[id].item, items[index]);
    EXPECT_EQ(RunPortrait(id, 0), gRunOpponents[id].trainer);
    EXPECT_EQ(RunBossPartnerPortrait(id), id == HG_WEATHER ? TRAINER_PIC_RUN_GROUDON : TRAINER_PIC_NONE);
    EXPECT_EQ(!!(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE), id == HG_WEATHER);
    if (id != HG_RAYQUAZA)
        EXPECT_EQ(RunNextPhase(RUN.floor + 1, FALSE), RUN_REWARD);
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    for (u32 seed = 0; seed < 12; seed++)
    {
        RUN.seed = seed;
        RunGenerateEnemy();
        EXPECT_EQ(gRunOpponent, id);
        EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], sizes[index]);
        EXPECT_EQ(GetTrainerTowerOpponentClass(), RunHoennBossClass(id));
        u8 name[32];
        GetTrainerTowerOpponentName(name);
        EXPECT(StringLength(name) && StringLength(name) <= TRAINER_NAME_LENGTH);
        EXPECT_EQ(RunCalculateRewards((struct RunBonuses){}).baseXp == 0, id == HG_RAYQUAZA);
        if (aces[index])
            EXPECT_EQ(GetMonData(&party[sizes[index] - 1], MON_DATA_SPECIES), aces[index]);
        for (u32 i = 0; i < sizes[index]; i++)
        {
            struct Pokemon *mon = &party[i];
            u32 s = GetMonData(mon, MON_DATA_SPECIES);
            if (id == HG_BRANDON)
                EXPECT(s == SPECIES_REGIROCK || s == SPECIES_REGICE || s == SPECIES_REGISTEEL);
            if (id == HG_DEOXYS)
                EXPECT_EQ(RunHoennBaseSpecies(s), SPECIES_DEOXYS);
            for (u32 j = 0; j < i; j++)
                EXPECT(s != GetMonData(&party[j], MON_DATA_SPECIES));
            EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), levels[index]);
            EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE, id == HG_RAYQUAZA);
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
            {
                u32 move = GetMonData(mon, MON_DATA_MOVE1 + j);
                EXPECT(move && move < MOVES_COUNT_GEN3);
                EXPECT(HoennLegalMove(s, levels[index], move));
                for (u32 k = 0; k < j; k++)
                    EXPECT(move != GetMonData(mon, MON_DATA_MOVE1 + k));
            }
            gRunOffers[0] = *mon;
            RunGenerateEnemy();
            EXPECT(SameBossRecruit(&gRunOffers[0], &party[i]));
        }
    }
}

TEST("Hoenn finale: the slower weather setter determines the coverage pool")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_READY;
    RUN.floor = RUN_GAUNTLET + HG_WEATHER - HG_BRANDON;
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 sun = 0, solar = 0, protect = 0;
    for (u32 seed = 0; seed < 128; seed++)
    {
        RUN.seed = seed;
        RunGenerateEnemy();
        EXPECT_EQ(GetMonAbility(&party[0]), ABILITY_DRIZZLE);
        EXPECT_EQ(GetMonAbility(&party[1]), ABILITY_DROUGHT);
        u32 kyogre = GetMonData(&party[0], MON_DATA_SPEED);
        u32 groudon = GetMonData(&party[1], MON_DATA_SPEED);
        EXPECT(kyogre != groudon);
        sun += groudon < kyogre;
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE3), groudon < kyogre ? MOVE_THUNDERBOLT : MOVE_THUNDER);
        EXPECT_EQ(GetMonData(&party[1], MON_DATA_MOVE1), MOVE_EARTHQUAKE);
        protect += GetMonData(&party[0], MON_DATA_MOVE4) == MOVE_PROTECT;
        if (GetMonData(&party[1], MON_DATA_MOVE4) == MOVE_SOLAR_BEAM)
        {
            EXPECT(groudon < kyogre);
            solar++;
        }
    }
    EXPECT(sun > 40 && sun < 88);
    EXPECT(solar > sun / 2 && solar < sun);
    EXPECT(protect > 40 && protect < 88);
}

TEST("Hoenn wild: one Eon roll, three distinct stages and no changes to trainer slots")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_WILD;
    RUN.floor = 2;
    u32 latias = 0, latios = 0, stages = 0;
    for (u32 seed = 0; seed < 1024; seed++)
    {
        RunSeedHoennSchedule(seed);
        EXPECT(RunCanContinue());
        u32 species = RunBeastSpecies();
        latias += species == SPECIES_LATIAS;
        latios += species == SPECIES_LATIOS;
        stages |= RUN.hoenn.roamerSlots;
        EXPECT_EQ(RUN.beastSlots, 0);
        EXPECT(!RUN.special || RUN.special >= SPECIAL_JOHTO_END);
        struct RunSave saved = RUN;
        RunSeedWild();
        EXPECT_EQ(saved.hoenn.doubleSlots, RUN.hoenn.doubleSlots);
        EXPECT_EQ(saved.hoenn.roamerSlots, RUN.hoenn.roamerSlots);
        EXPECT_EQ(saved.hoenn.roamerShiny, RUN.hoenn.roamerShiny);
        EXPECT_EQ(saved.hoenn.roamerSpecies, RunBeastSpecies());
    }
    EXPECT(latias > 90 && latias < 170);
    EXPECT(latios > 90 && latios < 170);
    EXPECT_EQ(stages, 0xFF);
}

TEST("Hoenn roaming: replay both escapes, final battle and exact offer across reloads")
{
    static const u32 seeds[] = {31, 3094, 6, 8};
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    RUN.draft = 3;
    for (u32 i = 0; i < ARRAY_COUNT(seeds); i++)
    {
        RunSeedHoennSchedule(seeds[i]);
        u32 finalFloor = 0;
        for (u32 stage = 0; stage < ARRAY_COUNT(RUN.bosses); stage++)
            if (RUN.hoenn.roamerSlots & (1u << stage))
                finalFloor = 2 + stage * RUN_STAGE_SIZE;
        u32 species = i % 2 ? SPECIES_LATIOS : SPECIES_LATIAS;
        EXPECT_EQ(RunBeastSpecies(), species);
        u32 seen = 0;
        struct Pokemon first = {};
        for (RUN.floor = 2; RUN.floor < RUN_GAUNTLET; RUN.floor += RUN_STAGE_SIZE)
        {
            RUN.phase = RUN_WILD;
            if (!RunBeastAppearance())
                continue;
            seen++;
            EXPECT_EQ(RunBeastAppearance(), seen);
            EXPECT_EQ(RunBeastFlees(), seen < 3);
            EXPECT(!RunHoennDoubleNext());
            RUN.evs[STAT_HP] = 14 * seen;
            struct RunSave saved = RUN;
            RunGenerateWild();
            EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 1);
            struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][0];
            if (seen == 1)
                first = *foe;
            EXPECT(SameBossRecruit(&first, foe));
            EXPECT_EQ(GetMonData(foe, MON_DATA_SPECIES), species);
            EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), RunLevel(finalFloor));
            EXPECT_EQ(GetMonAbility(foe), ABILITY_LEVITATE);
            EXPECT_EQ(GetMonData(foe, MON_DATA_IS_SHINY), i == 1);
            EXPECT_EQ(GetMonData(foe, MON_DATA_HELD_ITEM), ITEM_NONE);
            EXPECT_EQ(GetMonData(foe, MON_DATA_HP), GetMonData(foe, MON_DATA_MAX_HP));
            for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
                EXPECT(GetMonData(foe, f) >= (i == 1 ? 31 : 16));
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
                EXPECT(HoennLegalMove(species, RunLevel(finalFloor), GetMonData(foe, MON_DATA_MOVE1 + j)));
            RunSeedHoennSchedule(1);
            RUN = saved;
            EXPECT(RunCanContinue());
            RunContinue();
            RunGenerateWild();
            EXPECT(SameBossRecruit(&first, foe));
            RUN.phase = RUN_WILD_RECRUIT;
            EXPECT_EQ(RunCanContinue(), seen == 3);
            if (seen == 3)
            {
                EXPECT_EQ(RUN.floor, finalFloor);
                RunContinue();
                RunGenerateOffers();
                EXPECT(SameBossRecruit(&first, &gRunOffers[0]));
                EXPECT_EQ(GetMonData(&gRunOffers[0], MON_DATA_HP), GetMonData(foe, MON_DATA_HP));
                EXPECT_EQ(RunNextPhase(RUN.floor, TRUE), RUN_PREP);
            }
            RUN.phase = RUN_PREP;
            EXPECT_EQ(RunBeastAppearance(), 0);
        }
        EXPECT_EQ(seen, 3);
    }
}

TEST("Hoenn wild: normal encounters are single, stage-legal and replay unchanged")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    for (u32 seed = 0; seed < 8; seed++)
    {
        RunSeedHoennSchedule(seed);
        for (RUN.floor = 2; RUN.floor < RUN_GAUNTLET; RUN.floor += RUN_STAGE_SIZE)
        {
            RUN.phase = RunNextPhase(RUN.floor, FALSE);
            EXPECT_EQ(RUN.phase, RUN_WILD);
            if (RunBeastAppearance() || RunCurrentSpecial())
                continue;
            RunGenerateWild();
            EXPECT(!RunHoennDoubleNext());
            EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 1);
            struct Pokemon *foe = &gParties[B_TRAINER_OPPONENT_A][0];
            u32 species = GetMonData(foe, MON_DATA_SPECIES);
            EXPECT(species == SPECIES_JIRACHI || RunHoennCanRecruit(species, RunLevel(RUN.floor)));
            EXPECT_EQ(GetMonData(foe, MON_DATA_LEVEL), RunLevel(RUN.floor));
            EXPECT_EQ(GetMonData(foe, MON_DATA_HELD_ITEM), ITEM_NONE);
            for (u32 f = MON_DATA_HP_IV; f <= MON_DATA_SPDEF_IV; f++)
                EXPECT(GetMonData(foe, f) >= 16);
            RUN.phase = RUN_WILD_RECRUIT;
            EXPECT(RunCanContinue());
            RunGenerateOffers();
            EXPECT(SameBossRecruit(&gRunOffers[0], foe));
        }
    }
}

TEST("Hoenn wild: invalid species, slot counts and reserved stage conflicts cannot resume")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RunSeedHoennSchedule(8);
    RUN.phase = RUN_WILD;
    RUN.floor = 2;
    EXPECT(RunCanContinue());
    RUN.hoenn.specialStage = 1;
    EXPECT(!RunCanContinue());
    RUN.hoenn.specialStage = 0;
    RUN.hoenn.roamerSpecies = SPECIES_RAIKOU;
    EXPECT(!RunCanContinue());
    RUN.hoenn.roamerSpecies = SPECIES_NONE;
    EXPECT(!RunCanContinue());
    RUN.hoenn.roamerSpecies = SPECIES_LATIAS;
    RUN.hoenn.roamerSlots = 3;
    EXPECT(!RunCanContinue());
    RUN.hoenn.roamerSlots = 15;
    EXPECT(!RunCanContinue());
    RUN.hoenn.roamerSlots = 7;
    RUN.floor = 3;
    EXPECT(!RunCanContinue());
}

TEST("Hoenn presentation: every boss has regional setup, battle music and matching terrain")
{
    static const u16 setup[] = {
        MUS_GYM, MUS_GYM, MUS_GYM, MUS_GYM,
        MUS_GYM, MUS_GYM, MUS_GYM, MUS_GYM,
        MUS_VICTORY_ROAD, MUS_VICTORY_ROAD, MUS_VICTORY_ROAD, MUS_VICTORY_ROAD,
        MUS_AQUA_MAGMA_HIDEOUT, MUS_MT_CHIMNEY, MUS_RUSTBORO, MUS_AQUA_MAGMA_HIDEOUT,
        MUS_ROUTE110, MUS_VICTORY_ROAD, MUS_ROUTE110, MUS_ROUTE120,
        MUS_B_PYRAMID_TOP, MUS_VICTORY_ROAD, MUS_RG_ENCOUNTER_DEOXYS, MUS_ABNORMAL_WEATHER,
        MUS_CAVE_OF_ORIGIN, MUS_RAYQUAZA_APPEARS,
    };
    static const u16 battle[] = {
        MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER,
        MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER, MUS_VS_GYM_LEADER,
        MUS_VS_ELITE_FOUR, MUS_VS_ELITE_FOUR, MUS_VS_ELITE_FOUR, MUS_VS_ELITE_FOUR,
        MUS_VS_AQUA_MAGMA_LEADER, MUS_VS_AQUA_MAGMA_LEADER, MUS_VS_AQUA_MAGMA, MUS_VS_AQUA_MAGMA,
        MUS_VS_RIVAL, MUS_VS_RIVAL, MUS_VS_TRAINER, MUS_VS_WILD,
        MUS_VS_REGI, MUS_VS_CHAMPION, MUS_RG_VS_DEOXYS, MUS_VS_KYOGRE_GROUDON,
        MUS_VS_CHAMPION, MUS_VS_RAYQUAZA,
    };
    static const u8 terrain[] = {
        BATTLE_ENVIRONMENT_MOUNTAIN, BATTLE_ENVIRONMENT_GYM, BATTLE_ENVIRONMENT_LEADER,
        BATTLE_ENVIRONMENT_SAND, BATTLE_ENVIRONMENT_GYM, BATTLE_ENVIRONMENT_RAYQUAZA,
        BATTLE_ENVIRONMENT_LEADER, BATTLE_ENVIRONMENT_POND, BATTLE_ENVIRONMENT_SIDNEY,
        BATTLE_ENVIRONMENT_PHOEBE, BATTLE_ENVIRONMENT_GLACIA, BATTLE_ENVIRONMENT_DRAKE,
        BATTLE_ENVIRONMENT_GROUDON, BATTLE_ENVIRONMENT_UNDERWATER, BATTLE_ENVIRONMENT_MAGMA,
        BATTLE_ENVIRONMENT_AQUA, BATTLE_ENVIRONMENT_GRASS, BATTLE_ENVIRONMENT_CAVE,
        BATTLE_ENVIRONMENT_GRASS, BATTLE_ENVIRONMENT_LONG_GRASS, BATTLE_ENVIRONMENT_MOUNTAIN,
        BATTLE_ENVIRONMENT_CHAMPION, BATTLE_ENVIRONMENT_PLAIN, BATTLE_ENVIRONMENT_WATER,
        BATTLE_ENVIRONMENT_CAVE, BATTLE_ENVIRONMENT_RAYQUAZA,
    };

    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    EXPECT_EQ(RunSetupMusic(), MUS_BIRCH_LAB);
    u32 flags = gBattleTypeFlags;
    for (u32 i = 0; i < HG_END - HB_FIRST; i++)
    {
        u32 id = HB_FIRST + i;
        for (u32 seed = 0; seed < 1000; seed++)
        {
            RunSeedHoennSchedule(seed);
            if (RunIsHoennFinale(id) || RunBoss(3) == id)
                break;
        }
        RUN.floor = RunIsHoennFinale(id) ? RUN_GAUNTLET + id - HG_BRANDON : 3;
        RUN.phase = RUN_READY;
        gBattleTypeFlags = BATTLE_TYPE_TRAINER_TOWER | BATTLE_TYPE_TRAINER;
        EXPECT_EQ(RunBoss(RUN.floor), id);
        EXPECT_EQ(RunSetupMusic(), setup[i]);
        EXPECT_EQ(RunBattleMusic(id), battle[i]);
        EXPECT_EQ(RunBattleEnvironment(), terrain[i]);
        if (RunIsHoennBoss(id))
        {
            RUN.floor = 2;
            EXPECT_EQ(RunSetupMusic(), setup[i]);
            EXPECT_EQ(RunBattleEnvironment(), terrain[i]);
            RUN.phase = RUN_WILD;
            gBattleTypeFlags = BATTLE_TYPE_TRAINER_TOWER;
            EXPECT_EQ(RunBattleEnvironment(), terrain[i]);
        }
    }
    gBattleTypeFlags = flags;
    for (u32 i = 0; i < HT_COUNT; i++)
    {
        bool32 grunt = i == HT_MAGMA || i == HT_AQUA || i == HT_MAGMA_PAIR || i == HT_AQUA_PAIR;
        EXPECT_EQ(RunBattleMusic(HOENN_TRAINER_BASE + i), grunt ? MUS_VS_AQUA_MAGMA : MUS_VS_TRAINER);
    }
}

TEST("Hoenn economy: all Emerald machine IDs, prices and regional compatibility counts")
{
    static const u16 moves[] = {
        MOVE_FOCUS_PUNCH, MOVE_DRAGON_CLAW, MOVE_WATER_PULSE, MOVE_CALM_MIND, MOVE_ROAR,
        MOVE_TOXIC, MOVE_HAIL, MOVE_BULK_UP, MOVE_BULLET_SEED, MOVE_HIDDEN_POWER,
        MOVE_SUNNY_DAY, MOVE_TAUNT, MOVE_ICE_BEAM, MOVE_BLIZZARD, MOVE_HYPER_BEAM,
        MOVE_LIGHT_SCREEN, MOVE_PROTECT, MOVE_RAIN_DANCE, MOVE_GIGA_DRAIN, MOVE_SAFEGUARD,
        MOVE_FRUSTRATION, MOVE_SOLAR_BEAM, MOVE_IRON_TAIL, MOVE_THUNDERBOLT, MOVE_THUNDER,
        MOVE_EARTHQUAKE, MOVE_RETURN, MOVE_DIG, MOVE_PSYCHIC, MOVE_SHADOW_BALL,
        MOVE_BRICK_BREAK, MOVE_DOUBLE_TEAM, MOVE_REFLECT, MOVE_SHOCK_WAVE, MOVE_FLAMETHROWER,
        MOVE_SLUDGE_BOMB, MOVE_SANDSTORM, MOVE_FIRE_BLAST, MOVE_ROCK_TOMB, MOVE_AERIAL_ACE,
        MOVE_TORMENT, MOVE_FACADE, MOVE_SECRET_POWER, MOVE_REST, MOVE_ATTRACT,
        MOVE_THIEF, MOVE_STEEL_WING, MOVE_SKILL_SWAP, MOVE_SNATCH, MOVE_OVERHEAT,
        MOVE_CUT, MOVE_FLY, MOVE_SURF, MOVE_STRENGTH, MOVE_FLASH,
        MOVE_ROCK_SMASH, MOVE_WATERFALL, MOVE_DIVE,
    };
    static const u16 prices[] = {
        3500, 3500, 3500, 3500, 2000, 3500, 2000, 3500, 3500, 3500,
        2000, 2000, 6000, 3500, 3500, 3500, 3500, 2000, 3500, 2000,
        3500, 3500, 3500, 6000, 3500, 6000, 3500, 3500, 6000, 6000,
        3500, 3500, 3500, 3500, 6000, 6000, 2000, 3500, 3500, 3500,
        2000, 3500, 3500, 3500, 2000, 3500, 3500, 2000, 2000, 3500,
    };
    static const u8 compatible[] = {
        54, 11, 82, 34, 42, 195, 50, 17, 23, 195,
        141, 44, 83, 72, 96, 44, 195, 143, 46, 43,
        195, 63, 57, 55, 52, 68, 195, 70, 39, 73,
        64, 195, 34, 70, 47, 28, 50, 46, 76, 60,
        39, 195, 195, 195, 173, 73, 20, 25, 31, 15,
        52, 18, 53, 100, 87, 104, 44, 42,
    };

    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    EXPECT_EQ(ARRAY_COUNT(moves), 58);
    for (u32 i = 0; i < ARRAY_COUNT(moves); i++)
    {
        u32 item = i < 50 ? ITEM_TM01 + i : ITEM_HM01 + i - 50;
        EXPECT_EQ(GetItemTMHMMoveId(item), moves[i]);
        EXPECT_EQ(GetTMHMMoveId(GetItemTMHMIndex(item)), moves[i]);
        EXPECT_EQ(RunPrice(item), i < 50 ? prices[i] : 0);
        if (i < 50)
            EXPECT_EQ(GetItemPrice(item), prices[i]);
        u32 count = 0;
        for (u32 species = 1; species < ARRAY_COUNT(gHoennSpecies); species++)
            if (gHoennSpecies[species].pool && CanLearnTeachableMove(species, moves[i]))
                count++;
        EXPECT_EQ(count, compatible[i]);
    }
}

TEST("Hoenn tutor: every species fits the scrolling list with no known or duplicate moves")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_TUTOR;
    TEAM_SIZE = 1;
    for (u32 species = 1; species < ARRAY_COUNT(gHoennSpecies); species++)
    {
        if (!gHoennSpecies[species].pool)
            continue;
        struct RunTutorList list;
        CreateMon(&TEAM[0], species, MAX_LEVEL, 1, OTID_STRUCT_PLAYER_ID);
        RunTutorMoves(&TEAM[0], &list);
        EXPECT(list.count < RUN_TUTOR_CAPACITY);
        for (u32 j = 0; j < list.count; j++)
        {
            u32 move = list.moves[j];
            EXPECT(move && move < MOVES_COUNT_GEN3);
            EXPECT(!MonKnowsMove(&TEAM[0], move));
            // Goldeen and Seaking can relearn Waterfall by level.
            if (move == MOVE_SURF || move == MOVE_WATERFALL)
                EXPECT(list.sources[j] == TUTOR_LEVEL && HoennNaturalMove(species, MAX_LEVEL, move));
            for (u32 k = 0; k < j; k++)
                EXPECT(move != list.moves[k]);
        }
    }
}

TEST("Hoenn launch: seeded campaigns preserve encounter pacing and the full reward curve")
{
    u32 seed = 0;
    for (u32 i = 0; i < 12; i++) PARAMETRIZE { seed = i; }
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RunSeedHoennSchedule(seed);
    SetDoubleParties();
    u32 trainers = 0, doubles = 0, wilds = 0, recruits = 0, rewards = 0;
    u32 xp = RunXP(1), evs = 0;
    for (RUN.floor = 1; RUN.floor <= RUN_END; RUN.floor++)
    {
        if (RUN.floor > 1)
        {
            RUN.phase = RunNextPhase(RUN.floor, FALSE);
            if (RUN.phase == RUN_WILD)
            {
                RunGenerateWild();
                u32 expected = 1;
                const struct RunSpecialData *special = &gRunSpecials[RunCurrentSpecial()];
                while (expected < PARTY_SIZE && special->support[expected - 1])
                    expected++;
                EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], expected);
                wilds++;
            }
            else if (RUN.phase == RUN_RECRUIT)
                recruits++;
            if (RunNextPhase(RUN.floor, TRUE) == RUN_REWARD)
                rewards++;
        }
        RUN.phase = RUN_READY;
        EXPECT(RunCanContinue());
        RunGenerateEnemy();
        bool32 trainer = RUN.floor < RUN_GAUNTLET && RUN.floor % RUN_STAGE_SIZE;
        bool32 pair = !!(RunTrainerBattleFlags() & BATTLE_TYPE_DOUBLE);
        EXPECT_EQ(pair, RunHoennScheduledDouble(RUN.floor));
        u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
        EXPECT(count >= 1 + pair && count <= PARTY_SIZE);
        if (trainer)
        {
            trainers++;
            doubles += pair;
            u32 level = RunLevel(RUN.floor);
            EXPECT(count <= 3 + (level >= 20) + (level >= 35) + (level >= 50));
            for (u32 i = 0; i < count; i++)
            {
                u32 actual = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_LEVEL);
                EXPECT(actual <= level && actual + 2 >= level);
            }
        }
        struct RunRewards payout = RunCalculateRewards((struct RunBonuses){});
        EXPECT_EQ(payout.money, (600 + 70 * RUN.floor) * (trainer ? 1 : 2));
        xp += payout.xp;
        EXPECT_EQ(xp, RunXP(min(RUN.floor + 1, RUN_END)));
        RUN.evs[payout.stat] += payout.evGain;
        evs += payout.evGain;
    }
    EXPECT_EQ(trainers, 16);
    EXPECT_EQ(doubles, 5);
    EXPECT_EQ(wilds, 8);
    EXPECT_EQ(recruits, 16);
    EXPECT_EQ(rewards, 14);
    EXPECT_EQ(evs, 16 * 14 + 13 * 20);
}

TEST("Hoenn specials: a single independent roll reserves one wild slot clear of roamers")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    u32 total = 0, both = 0, seen = 0;
    for (u32 seed = 0; seed < 1024; seed++)
    {
        RunSeedHoennSchedule(seed);
        if (!RUN.special)
        {
            EXPECT_EQ(RUN.hoenn.specialStage, 0);
            continue;
        }
        total++;
        both += !!RunBeastSpecies();
        EXPECT(RUN.special >= SPECIAL_JOHTO_END && RUN.special < SPECIAL_COUNT);
        seen |= 1u << (RUN.special - SPECIAL_JOHTO_END);
        RUN.phase = RUN_WILD;
        for (RUN.floor = 2; RUN.floor < RUN_GAUNTLET; RUN.floor += RUN_STAGE_SIZE)
        {
            EXPECT(RunCanContinue());
            EXPECT_EQ(RunCurrentSpecial(), RUN.floor == RunSpecialFloor(RUN.special) ? RUN.special : SPECIAL_NONE);
        }
    }
    EXPECT(total > 200 && total < 310);
    EXPECT(both > 32 && both < 96);
    for (u32 id = SPECIAL_JOHTO_END; id < SPECIAL_COUNT; id++)
        if (gRunSpecials[id].species)
            EXPECT(seen & (1u << (id - SPECIAL_JOHTO_END)));
}

TEST("Hoenn specials: battle, reload and recruitment preserve the featured partner")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    SetDoubleParties();
    RUN.hoenn.roamerSpecies = RUN.hoenn.roamerSlots = RUN.hoenn.roamerShiny = 0;
    for (u32 id = SPECIAL_JOHTO_END; id < SPECIAL_COUNT; id++)
    {
        const struct RunSpecialData *data = &gRunSpecials[id];
        if (!data->species)
            continue;
        RUN.special = id;
        RUN.phase = RUN_WILD;
        RUN.floor = data->floor;
        RUN.hoenn.specialStage = RUN.floor / RUN_STAGE_SIZE + 1;
        EXPECT(RunCanContinue());
        RunGenerateWild();
        u32 count = gPartiesCount[B_TRAINER_OPPONENT_A];
        EXPECT(count >= 1 && count <= 3);
        struct Pokemon foe = gParties[B_TRAINER_OPPONENT_A][count - 1];
        EXPECT_EQ(GetMonData(&foe, MON_DATA_SPECIES), data->species);
        EXPECT_EQ(GetMonData(&foe, MON_DATA_LEVEL), RunLevel(data->floor));
        EXPECT_EQ(GetMonData(&foe, MON_DATA_HELD_ITEM), data->item);
        EXPECT_EQ(GetMonData(&foe, MON_DATA_IVS), 0x3FFFFFFF);
        EXPECT_EQ(GetNature(&foe), data->nature);
        EXPECT(GetMonAbility(&foe) != ABILITY_NONE);
        EXPECT(!data->shiny || GetMonData(&foe, MON_DATA_IS_SHINY));
        EXPECT(!RunHoennCanRecruit(data->species, 100));
        EXPECT(RunHoennBaseSpecies(data->species));
        RUN.phase = RUN_WILD_RECRUIT;
        RunContinue();
        RunGenerateOffers();
        EXPECT(SameBossRecruit(&foe, &gRunOffers[0]));
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Incognito changes type more than once without switching")
{
    GIVEN {
        PLAYER(SPECIES_KECLEON_INCOGNITO);
        OPPONENT(SPECIES_SNORLAX) { MaxHP(900); HP(900); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDERBOLT); }
        TURN { MOVE(player, MOVE_ICE_BEAM); }
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_ICE);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Too Much Water switches off at exactly half HP", s16 damage)
{
    u32 hp;
    PARAMETRIZE { hp = 101; }
    PARAMETRIZE { hp = 100; }
    GIVEN {
        PLAYER(SPECIES_WAILORD_RATING) { MaxHP(200); HP(hp); }
        OPPONENT(SPECIES_SNORLAX) { MaxHP(900); HP(900); }
    } WHEN {
        TURN { MOVE(player, MOVE_SURF); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, results[1].damage * 3 / 2);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Living Fossil prevents Head Smash recoil")
{
    GIVEN {
        PLAYER(SPECIES_RELICANTH_BRAILLE);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_HEAD_SMASH); }
    } SCENE {
        HP_BAR(opponent);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Secret Keeper triggers Secret Power on plain terrain")
{
    GIVEN {
        PLAYER(SPECIES_EXPLOUD_SECRET);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_SECRET_POWER); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_PARALYSIS);
    }
}

TEST("Hoenn specials: Peeko, Twig and Dreamer evolve into their own variants")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    const u16 paths[][4] = {
        {SPECIES_WINGULL_PEEKO, 25, SPECIES_PELIPPER_PEEKO, ABILITY_DRIZZLE},
        {SPECIES_GROVYLE_TWIG, 36, SPECIES_SCEPTILE_TWIG, ABILITY_SWORDSMAN},
        {SPECIES_BAGON_DREAMER, 43, SPECIES_SHELGON_DREAMER, ABILITY_DREAM_FLIGHT},
        {SPECIES_SHELGON_DREAMER, 50, SPECIES_SALAMENCE_DREAMER, ABILITY_AERILATE},
        {SPECIES_MUDKIP_MUDKIPZ, 100, SPECIES_NONE, ABILITY_NONE},
    };
    for (u32 i = 0; i < ARRAY_COUNT(paths); i++)
    {
        struct Pokemon mon;
        CreateMon(&mon, paths[i][0], paths[i][1], 2, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(HoennTarget(&mon, ITEM_NONE), paths[i][2]);
        if (paths[i][2])
            EXPECT_EQ(GetSpeciesAbility(paths[i][2], 0), paths[i][3]);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Waterworks raises Special Attack after direct hits")
{
    GIVEN {
        PLAYER(SPECIES_TORKOAL_SMOKEY);
        OPPONENT(SPECIES_POOCHYENA);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Dreamer avoids Ground moves before evolution")
{
    GIVEN {
        PLAYER(SPECIES_BAGON_DREAMER);
        OPPONENT(SPECIES_GOLEM);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE); }
    } SCENE {
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Twig gains Speed on a knockout")
{
    GIVEN {
        PLAYER(SPECIES_GROVYLE_TWIG);
        OPPONENT(SPECIES_WINGULL) { HP(1); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_QUICK_ATTACK); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Hoenn specials: an ally's Thunderbolt gives Voltage both boosts and no damage")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU);
        PLAYER(SPECIES_SWELLOW_VOLTAGE);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_THUNDERBOLT, target: playerRight); }
    } SCENE {
        ABILITY_POPUP(playerRight, ABILITY_THUNDER_ARMOR);
        NOT HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Beauty Sleep loses one turn after Rest")
{
    GIVEN {
        PLAYER(SPECIES_MILOTIC_TILES) { HP(20); MaxHP(300); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_REST); }
        TURN { MOVE(player, MOVE_SURF); }
        TURN { MOVE(player, MOVE_SURF); }
    } SCENE {
        HP_BAR(player, hp: 300);
        MESSAGE("Milotic is fast asleep.");
        MESSAGE("Milotic woke up!");
        HP_BAR(opponent);
    } THEN {
        EXPECT(!(player->status1 & STATUS1_SLEEP));
    }
}

TEST("Hoenn specials: Six Tiles evolves on the next level and Menace scavenges with an item")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    TEAM_SIZE = 1;
    CreateMon(&TEAM[0], SPECIES_FEEBAS_TILES, 36, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(HoennTarget(&TEAM[0], ITEM_NONE), SPECIES_MILOTIC_TILES);
    CreateMon(&TEAM[0], SPECIES_ZIGZAGOON_MENACE, 20, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(HoennTarget(&TEAM[0], ITEM_NONE), SPECIES_LINOONE_MENACE);
    u16 held = ITEM_SILK_SCARF;
    SetMonData(&TEAM[0], MON_DATA_HELD_ITEM, &held);
    RUN.phase = RUN_READY;
    RUN.floor = 1;
    u32 found = 0;
    for (RUN.seed = 0; RUN.seed < 512; RUN.seed++)
    {
        u32 item = RunScavenge();
        EXPECT_EQ(item, RunScavenge());
        if (item)
        {
            EXPECT(GetItemPocket(item) != POCKET_BERRIES);
            found++;
        }
    }
    EXPECT(found > 110 && found < 195);
    RUN.phase = RUN_WILD;
    EXPECT_EQ(RunScavenge(), ITEM_NONE);
}

TEST("Hoenn specials: Surprise has two stable personality branches with distinct final forms")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_WILD;
    RUN.special = SPECIAL_SURPRISE;
    RUN.hoenn.specialStage = 1;
    RUN.hoenn.roamerSpecies = RUN.hoenn.roamerSlots = RUN.hoenn.roamerShiny = 0;
    RUN.floor = 2;
    u32 silk = 0;
    for (RUN.seed = 0; RUN.seed < 128; RUN.seed++)
    {
        RunGenerateOffers();
        u32 cocoon = HoennTarget(&gRunOffers[0], ITEM_NONE);
        EXPECT(cocoon == SPECIES_SILCOON_SURPRISE || cocoon == SPECIES_CASCOON_SURPRISE);
        silk += cocoon == SPECIES_SILCOON_SURPRISE;
        RunGenerateOffers();
        EXPECT_EQ(HoennTarget(&gRunOffers[0], ITEM_NONE), cocoon);
        CreateMon(&gRunOffers[0], cocoon, 10, 1, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(HoennTarget(&gRunOffers[0], ITEM_NONE), cocoon == SPECIES_SILCOON_SURPRISE
            ? SPECIES_BEAUTIFLY_SURPRISE : SPECIES_DUSTOX_SURPRISE);
    }
    EXPECT(silk > 42 && silk < 86);
}

SINGLE_BATTLE_TEST("Hoenn specials: Butterfly Effect dances only on the first entry")
{
    GIVEN {
        PLAYER(SPECIES_BEAUTIFLY_SURPRISE);
        PLAYER(SPECIES_RALTS);
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_BUTTERFLY_EFFECT);
        MESSAGE("Beautifly's Sp. Atk rose!");
        MESSAGE("Beautifly's Sp. Def rose!");
        MESSAGE("Beautifly's Speed rose!");
        NOT ABILITY_POPUP(player, ABILITY_BUTTERFLY_EFFECT);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Toxic Dust badly poisons on 30 percent of damaging hits")
{
    PASSES_RANDOMLY(3, 10, RNG_TOXIC_CHAIN);
    GIVEN {
        PLAYER(SPECIES_DUSTOX_SURPRISE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_GUST); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_TOXIC_POISON);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Climate Control uses attack type, changes form before damage and keeps sand immunity")
{
    enum Move move;
    u32 weather, form;
    PARAMETRIZE { move = MOVE_EMBER; weather = B_WEATHER_SUN; form = SPECIES_CASTFORM_CLIMATE_SUN; }
    PARAMETRIZE { move = MOVE_WATER_GUN; weather = B_WEATHER_RAIN; form = SPECIES_CASTFORM_CLIMATE_RAIN; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; weather = B_WEATHER_HAIL; form = SPECIES_CASTFORM_CLIMATE_HAIL; }
    PARAMETRIZE { move = MOVE_ROCK_TOMB; weather = B_WEATHER_SANDSTORM; form = SPECIES_CASTFORM_CLIMATE; }
    PARAMETRIZE { move = MOVE_EARTHQUAKE; weather = B_WEATHER_SANDSTORM; form = SPECIES_CASTFORM_CLIMATE; }
    PARAMETRIZE { move = MOVE_STEEL_WING; weather = B_WEATHER_SANDSTORM; form = SPECIES_CASTFORM_CLIMATE; }
    GIVEN {
        PLAYER(SPECIES_CASTFORM_CLIMATE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_CLIMATE_CONTROL);
        if (form != SPECIES_CASTFORM_CLIMATE)
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        HP_BAR(opponent);
        NOT HP_BAR(player);
    } THEN {
        EXPECT(gBattleWeather & weather);
        EXPECT_EQ(player->species, form);
        EXPECT_EQ(gBattleStruct->weatherDuration, 0);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Forecast can change weather repeatedly and preserve it across other attacks")
{
    enum Move other;
    PARAMETRIZE { other = MOVE_WILL_O_WISP; }
    PARAMETRIZE { other = MOVE_THUNDERBOLT; }
    GIVEN {
        PLAYER(SPECIES_CASTFORM_CLIMATE);
        OPPONENT(SPECIES_SNORLAX) { MaxHP(2000); HP(2000); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLAMETHROWER); }
        TURN { MOVE(player, MOVE_SURF); }
        TURN { MOVE(player, MOVE_WEATHER_BALL); }
        TURN { MOVE(player, other); }
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
        EXPECT_EQ(player->species, SPECIES_CASTFORM_CLIMATE_RAIN);
    }
}

SINGLE_BATTLE_TEST("Hoenn specials: Climate Control respects Air Lock")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_CLIMATE);
        OPPONENT(SPECIES_RAYQUAZA);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
        EXPECT_EQ(player->species, SPECIES_CASTFORM_CLIMATE);
    }
}

TEST("Hoenn specials: Double A is one recruit with both Emerald learnsets")
{
    EXPECT(RunStartRegion(RUN_REGION_HOENN));
    RUN.phase = RUN_WILD;
    RUN.floor = 11;
    RUN.special = SPECIAL_DOUBLE_A;
    RUN.hoenn.specialStage = 4;
    RUN.hoenn.roamerSpecies = RUN.hoenn.roamerSlots = RUN.hoenn.roamerShiny = 0;
    EXPECT(RunCanContinue());
    RunGenerateWild();
    EXPECT_EQ(gPartiesCount[B_TRAINER_OPPONENT_A], 1);
    struct Pokemon mon = gParties[B_TRAINER_OPPONENT_A][0];
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_PLUSLE_DOUBLE_A);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 28);
    EXPECT_EQ(GetMonAbility(&mon), ABILITY_PERFECT_POLARITY);
    EXPECT_EQ(GetNature(&mon), NATURE_TIMID);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_MAGNET);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE1), MOVE_THUNDERBOLT);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE2), MOVE_HELPING_HAND);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE3), MOVE_ENCORE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE4), MOVE_WISH);
    RUN.phase = RUN_TUTOR;
    struct RunTutorList list;
    RunTutorMoves(&mon, &list);
    EXPECT(HasHoennLesson(&list, MOVE_FAKE_TEARS, TUTOR_LEVEL));
    EXPECT(HasHoennLesson(&list, MOVE_CHARM, TUTOR_LEVEL));
    for (u32 i = 0; i < list.count; i++)
        EXPECT_NE(list.moves[i], MOVE_ELECTROWEB);
    EXPECT(!CanLearnTeachableMove(SPECIES_PLUSLE_DOUBLE_A, MOVE_ELECTROWEB));
    EXPECT_EQ(GetSpeciesAbility(SPECIES_PLUSLE, 0), ABILITY_PLUS);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MINUN, 0), ABILITY_MINUS);
}

SINGLE_BATTLE_TEST("Hoenn specials: Perfect Polarity gives both special stats a 1.5 multiplier in singles", s16 dealt, s16 taken)
{
    enum Species species;
    u32 stat;
    PARAMETRIZE { species = SPECIES_PLUSLE_DOUBLE_A; stat = 100; }
    PARAMETRIZE { species = SPECIES_PLUSLE; stat = 150; }
    PARAMETRIZE { species = SPECIES_PLUSLE; stat = 100; }
    GIVEN {
        PLAYER(species) { SpAttack(stat); SpDefense(stat); Speed(200); MaxHP(800); HP(800); }
        OPPONENT(SPECIES_WOBBUFFET) { SpAttack(100); SpDefense(100); Speed(50); MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].dealt);
        HP_BAR(player, captureDamage: &results[i].taken);
    } FINALLY {
        EXPECT_EQ(results[0].dealt, results[1].dealt);
        EXPECT_EQ(results[0].taken, results[1].taken);
        EXPECT_GT(results[0].dealt, results[2].dealt);
        EXPECT_GT(results[2].taken, results[0].taken);
    }
}

DOUBLE_BATTLE_TEST("Hoenn specials: Perfect Polarity works beside an unrelated ally and leaves physical stats alone", s16 dealt, s16 taken)
{
    enum Species species;
    enum Move move;
    u32 stat;
    PARAMETRIZE { species = SPECIES_PLUSLE_DOUBLE_A; stat = 100; move = MOVE_WATER_GUN; }
    PARAMETRIZE { species = SPECIES_PLUSLE; stat = 150; move = MOVE_WATER_GUN; }
    PARAMETRIZE { species = SPECIES_PLUSLE_DOUBLE_A; stat = 100; move = MOVE_TACKLE; }
    PARAMETRIZE { species = SPECIES_PLUSLE; stat = 100; move = MOVE_TACKLE; }
    GIVEN {
        PLAYER(species) { Attack(100); Defense(100); SpAttack(stat); SpDefense(stat); Speed(200); MaxHP(800); HP(800); }
        PLAYER(SPECIES_KECLEON) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); MaxHP(800); HP(800); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(30); }
    } WHEN {
        TURN { MOVE(playerLeft, move, target: opponentLeft); MOVE(opponentLeft, move, target: playerLeft); }
    } SCENE {
        HP_BAR(opponentLeft, captureDamage: &results[i].dealt);
        HP_BAR(playerLeft, captureDamage: &results[i].taken);
    } FINALLY {
        EXPECT_EQ(results[0].dealt, results[1].dealt);
        EXPECT_EQ(results[0].taken, results[1].taken);
        EXPECT_EQ(results[2].dealt, results[3].dealt);
        EXPECT_EQ(results[2].taken, results[3].taken);
    }
}
