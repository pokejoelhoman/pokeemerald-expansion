#include "global.h"
#include "overworld.h"
#include "run.h"
#include "test/test.h"

TEST("Regional wins: only a completed legacy checkpoint can identify a historical win")
{
    SetGameStat(GAME_STAT_ENTERED_HOF, 7);
    for (u32 region = 0; region < RUN_REGION_COUNT; region++)
    {
        u32 stat = GAME_STAT_REGION_WINS_START + region;
        SetGameStat(stat, 0);
        EXPECT(RunStartRegion(region));
        RUN.floor = RUN_END;
        RUN.phase = RUN_LOST;
        RunContinue();
        EXPECT_EQ(GetGameStat(stat), 0);
        EXPECT_EQ(RunRegionWins(region), 0);
        RUN.phase = RUN_WON;
        EXPECT_EQ(RunRegionWins(region), 1);
        EXPECT_EQ(GetGameStat(stat), 0); // Title preview must be read-only.
        RunContinue();
        RunContinue();
        EXPECT_EQ(GetGameStat(stat), 1);
        SetGameStat(stat, region + 2);
        RunContinue();
        EXPECT_EQ(GetGameStat(stat), region + 2);
    }
    RunChooseRegion();
    EXPECT(RunStartRegion(RUN_REGION_KANTO));
    for (u32 region = 0; region < RUN_REGION_COUNT; region++)
        EXPECT_EQ(GetGameStat(GAME_STAT_REGION_WINS_START + region), region + 2);
    EXPECT_EQ(GetGameStat(GAME_STAT_ENTERED_HOF), 7);
}
