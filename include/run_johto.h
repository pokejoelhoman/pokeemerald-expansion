#ifndef GUARD_RUN_JOHTO_H
#define GUARD_RUN_JOHTO_H

#include "run.h"

// Also called from engine lookups outside an active run, including startup.
static inline bool32 RunIsJohto(void)
{
    return gSaveBlock1Ptr && RUN.version == RUN_VERSION && RUN.region == RUN_REGION_JOHTO;
}

enum JohtoPool
{
    JOHTO_UNAVAILABLE,
    JOHTO_FULL_ONLY,
    JOHTO_BOTH,
};

struct JohtoSpecies
{
    u8 pool, previous, level, bossLevel;
    u8 babyNature; // Zero for non-babies. Stored as nature + 1.
    u8 bossEvolution;
    u16 abilities[2];
    u8 power[4];
};

extern const struct JohtoSpecies gJohtoSpecies[SPECIES_CELEBI + 1];
bool32 RunChooseTyrogueEvolution(u32 slot);
u32 RunJohtoBossEvolution(u32 species, u32 floor);

#endif
