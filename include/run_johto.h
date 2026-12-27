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

enum JohtoTrainerId
{
    JT_LASS,
    JT_FISHER,
    JT_POKEFAN,
    JT_TWINS,
    JT_BEAUTY,
    JT_BLACKBELT,
    JT_GRUNT,
    JT_BIKER,
    JT_SAILOR,
    JT_OFFICER,
    JT_HIKER,
    JT_CAMPER,
    JT_POKEMANIAC,
    JT_BOARDER,
    JT_SUPERNERD,
    JT_SCIENTIST,
    JT_PSYCHIC,
    JT_FIREBREATHER,
    JT_GUITARIST,
    JT_JUGGLER,
    JT_SAGE,
    JT_MEDIUM,
    JT_COOLTRAINER,
    JT_PICNICKER,
    JT_SCHOOLBOY,
    JT_YOUNGSTER,
    JT_BUGCATCHER,
    JT_BIRDKEEPER,
    JT_SWIMMER,
    JT_BURGLAR,
    JT_COUNT,
};

struct JohtoFamily
{
    u8 weight;
    bool8 focused;
    u8 forms[5];
};

struct JohtoTrainer
{
    u8 stat;
    struct
    {
        u8 trainerClass, portrait;
        const u8 *name;
    } variants[2];
    struct JohtoFamily families[12];
};

#define JOHTO_TRAINER_BASE (FINAL_BOSS + 1)
static inline bool32 RunIsJohtoTrainer(u32 id)
{
    return id >= JOHTO_TRAINER_BASE && id < JOHTO_TRAINER_BASE + JT_COUNT;
}

extern const struct JohtoTrainer gJohtoTrainers[JT_COUNT];
u32 RunJohtoTrainerAt(u32 seed, u32 floor);

enum JohtoBoss
{
    JB_FIRST = JOHTO_TRAINER_BASE + JT_COUNT,
    JB_FALKNER = JB_FIRST,
    JB_BUGSY,
    JB_WHITNEY,
    JB_MORTY,
    JB_CHUCK,
    JB_JASMINE,
    JB_PRYCE,
    JB_CLAIR,
    JB_WILL,
    JB_KOGA,
    JB_BRUNO,
    JB_KAREN,
    JB_ARCHER,
    JB_ARIANA,
    JB_PROTON,
    JB_PETREL,
    JB_EUSINE,
    JB_KIMONO_GIRLS,
    JB_SUDOWOODO,
    JB_RED_GYARADOS,
    JB_SILVER,
    JB_END,
    JB_COUNT = JB_END - JB_FIRST,
};

static inline bool32 RunIsJohtoBoss(u32 id)
{
    return id >= JB_FIRST && id < JB_END;
}

u32 RunSilverStarter(u32 seed);
u8 RunJohtoBossClass(u32 id);
u8 RunJohtoBossEnvironment(u32 id);

enum JohtoFinale
{
    JG_OAK = JB_END, JG_SILVER, JG_LANCE, JG_LEADERS, JG_TOWERS, JG_RED, JG_END,
};
_Static_assert(JG_END - JG_OAK == RUN_END - RUN_GAUNTLET + 1, "Johto finale length");

static inline bool32 RunIsJohtoFinale(u32 id)
{
    return id >= JG_OAK && id < JG_END;
}

u8 RunLeaderPortrait(u32 species);
const u8 *RunLeaderName(u32 species);
u32 RunJohtoLeaderAt(u32 seed, u32 slot);

u32 RunBeastAppearance(void);
u32 RunBeastSpecies(void);

static inline bool32 RunBeastFlees(void)
{
    u32 appearance = RunBeastAppearance();
    return appearance == 1 || appearance == 2;
}

#endif
