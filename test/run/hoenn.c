#include "global.h"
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
