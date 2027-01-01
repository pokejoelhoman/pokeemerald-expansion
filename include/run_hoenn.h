#ifndef GUARD_RUN_HOENN_H
#define GUARD_RUN_HOENN_H

#include "run_johto.h"

static inline bool32 RunIsHoenn(void)
{
    return gSaveBlock1Ptr && RUN.version == RUN_VERSION && RUN.region == RUN_REGION_HOENN;
}

enum HoennPool
{
    HOENN_UNAVAILABLE,
    HOENN_STANDARD,
    HOENN_EVOLUTION_ONLY,
    HOENN_MYTHICAL,
    HOENN_ROAMING,
    HOENN_GAUNTLET_ONLY,
};

struct HoennSpecies
{
    u16 previous;
    u8 pool, level, bossLevel;
    bool8 isBaby;
    u8 power[4];
};

extern const struct HoennSpecies gHoennSpecies[SPECIES_DEOXYS + 1];
bool32 RunHoennCanRecruit(u32 species, u32 level);

// Save opponent IDs separately from species IDs. Reserve the regular trainer
// range now so adding the rosters won't change an existing boss schedule.
enum HoennOpponent
{
    HOENN_TRAINER_BASE = JG_END,
    HOENN_SINGLES = 32,
    HOENN_PAIRS = 8,
    HB_FIRST = HOENN_TRAINER_BASE + HOENN_SINGLES + HOENN_PAIRS,
    HB_ROXANNE = HB_FIRST, HB_BRAWLY, HB_WATTSON, HB_FLANNERY,
    HB_NORMAN, HB_WINONA, HB_TATE_LIZA, HB_JUAN,
    HB_SIDNEY, HB_PHOEBE, HB_GLACIA, HB_DRAKE,
    HB_MAXIE, HB_ARCHIE, HB_MAGMA_ADMINS, HB_AQUA_ADMINS,
    HB_MAY, HB_WALLY, HB_WINSTRATES, HB_KECLEON,
    HB_END,
    HB_COUNT = HB_END - HB_FIRST,
    HG_BRANDON = HB_END, HG_WALLACE, HG_DEOXYS, HG_WEATHER, HG_STEVEN, HG_RAYQUAZA, HG_END,
};
_Static_assert(HB_COUNT == 20 && HG_END <= 256, "Hoenn boss IDs must fit the saved schedule");
_Static_assert(HG_END - HG_BRANDON == RUN_END - RUN_GAUNTLET + 1, "Hoenn finale length");

#define HOENN_DOUBLE_COUNT 5
void RunSeedHoennSchedule(u32 seed);
bool32 RunHoennDoubleAt(u32 floor);
bool32 RunHoennScheduleValid(void);

#endif
