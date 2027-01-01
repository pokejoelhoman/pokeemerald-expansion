#include "global.h"
#include "pokemon.h"
#include "run_hoenn.h"
#include "test/test.h"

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
        EXPECT_EQ(RUN.special, SPECIAL_NONE);
        EXPECT_EQ(RunBeastSpecies(), SPECIES_NONE);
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
    EXPECT_EQ(RUN.hoenn.roamerSpecies, SPECIES_NONE);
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
