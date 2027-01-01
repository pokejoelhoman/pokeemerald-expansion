#ifndef GUARD_RUN_HOENN_H
#define GUARD_RUN_HOENN_H

#include "run_johto.h"
#include "pokemon.h"

static inline bool32 RunIsHoenn(void)
{
    return gSaveBlock1Ptr && RUN.version == RUN_VERSION && RUN.region == RUN_REGION_HOENN;
}

u32 RunScavenge(void);
u32 RunHoennBossEvolution(u32 species, u32 floor);
void RunHoennRecordFaint(struct Pokemon *mon);
u32 RunHoennShedinjaTarget(u32 slot);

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
    u8 abilities[2];
};

extern const struct HoennSpecies gHoennSpecies[SPECIES_DEOXYS + 1];
bool32 RunHoennCanRecruit(u32 species, u32 level);

// Forms share the regional species entry but may have different move lists.
static inline u32 RunHoennBaseSpecies(u32 species)
{
    if (species >= SPECIES_SPINDA_TIPSY && species < SPECIES_CUSTOM_END)
        species = GetBaseSpecies(species);
    if (species == SPECIES_CASTFORM_CLIMATE)
        return SPECIES_CASTFORM;
    if (species >= SPECIES_CASTFORM_SUNNY && species <= SPECIES_CASTFORM_SNOWY)
        return SPECIES_CASTFORM;
    if (species >= SPECIES_DEOXYS_ATTACK && species <= SPECIES_DEOXYS_SPEED)
        return SPECIES_DEOXYS;
    return species < ARRAY_COUNT(gHoennSpecies) && gHoennSpecies[species].pool ? species : SPECIES_NONE;
}

struct HoennMoves
{
    const struct LevelUpMove *levels;
    const u16 *machines, *eggs, *tutors;
};

const struct HoennMoves *RunHoennMoves(u32 species);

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

static inline bool32 RunIsHoennBoss(u32 id)
{
    return id >= HB_FIRST && id < HB_END;
}

static inline bool32 RunIsHoennFinale(u32 id)
{
    return id >= HG_BRANDON && id < HG_END;
}

u8 RunHoennBossClass(u32 id);
u8 RunBossPartnerPortrait(u32 id);
u8 RunWinstratePortrait(u32 species);
const u8 *RunWinstrateName(u32 species);

enum HoennTrainerId
{
    HT_BREEDER, HT_FAN, HT_FISHER, HT_LASS,
    HT_SAILOR, HT_SWIMMER_F, HT_BLACK_BELT, HT_BATTLE_GIRL,
    HT_EXPERT, HT_MAGMA, HT_DRAGON, HT_HIKER,
    HT_RUIN, HT_MANIAC, HT_BUG_MANIAC, HT_COLLECTOR,
    HT_PSYCHIC, HT_GUITARIST, HT_KINDLER, HT_HEX,
    HT_SCHOOL, HT_AROMA, HT_RANGER, HT_PARASOL,
    HT_SWIMMER_M, HT_AQUA, HT_YOUNGSTER, HT_BUG,
    HT_BIRD, HT_TRIATHLETE, HT_NINJA, HT_COOL,
    HT_INTERVIEWER, HT_TWINS, HT_COUPLE, HT_SIBLINGS,
    HT_STUDENTS, HT_ELDERS, HT_MAGMA_PAIR, HT_AQUA_PAIR,
    HT_COUNT
};
_Static_assert((int)HT_INTERVIEWER == HOENN_SINGLES && HT_COUNT == HOENN_SINGLES + HOENN_PAIRS, "Trainer schedule ranges");

struct HoennTrainer
{
    u8 stat, trainerClass;
    struct
    {
        u8 portrait;
        const u8 *name;
    } variants[2];
    struct
    {
        u16 species;
        u8 weight;
    } families[10];
};

extern const struct HoennTrainer gHoennTrainers[HT_COUNT];
static inline bool32 RunIsHoennTrainer(u32 id)
{
    return id >= HOENN_TRAINER_BASE && id < HB_FIRST;
}

u32 RunHoennTrainerAt(u32 floor);

#define HOENN_DOUBLE_COUNT 5
void RunSeedHoennSchedule(u32 seed);
bool32 RunHoennDoubleAt(u32 floor);
bool32 RunHoennScheduledDouble(u32 floor);
bool32 RunHoennDoubleNext(void);
u32 RunTrainerBattleFlags(void);
bool32 RunHoennScheduleValid(void);

#endif
