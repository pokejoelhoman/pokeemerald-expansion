// Pools list the strongest form. We walk back to the legal stage at the rolled level.
#define ENTRY(id, label, trainerId, statId, prize, ...) \
    [id] = {COMPOUND_STRING(label), TRAINER_##trainerId, ITEM_##prize, STAT_##statId, {__VA_ARGS__}}
const struct Encounter gRunOpponents[] =
{
    ENTRY(BUG_CATCHER,"Bug Catcher",NONE,SPEED,NONE,12,15,47,49,123,127),
    ENTRY(HIKER,"Hiker",NONE,DEF,NONE,76,95,112,68,57,28,51,139,141),
    ENTRY(LASS,"Lass",NONE,HP,NONE,36,40,45,31,18,34,108,113),
    ENTRY(SCIENTIST,"Scientist",NONE,SPATK,NONE,82,101,89,110,125,132,137),
    ENTRY(TEAM_ROCKET,"Rocket",NONE,ATK,NONE,20,24,42,110,28,53),
    ENTRY(COOLTRAINER,"Cooltrainer",NONE,SPDEF,NONE,9,6,3,59,65,130,103,134,135,136),
    ENTRY(BIKER,"Biker",NONE,ATK,NONE,89,110,24,34),
    ENTRY(SWIMMER,"Swimmer",NONE,SPEED,NONE,62,91,121,119,73,117,55,87,139),
    ENTRY(PSYCHIC,"Psychic",NONE,SPATK,NONE,65,97,80,103,122),
    ENTRY(BIRD_KEEPER,"Bird Keeper",NONE,SPEED,NONE,18,22,85,83,42),
    ENTRY(BLACK_BELT,"Black Belt",NONE,ATK,NONE,68,57,106,107),
    ENTRY(FISHERMAN,"Fisherman",NONE,HP,NONE,130,119,73,99,117,91,141),
    ENTRY(BROCK,"Brock",LEADER_BROCK,DEF,TM39,95,76,38,42),
    ENTRY(MISTY,"Misty",LEADER_MISTY,SPEED,HM03,121,55,119,87),
    ENTRY(SURGE,"Lt. Surge",LEADER_LT_SURGE,ATK,TM24,26,101,82,125),
    ENTRY(ERIKA,"Erika",LEADER_ERIKA,SPDEF,TM19,45,71,114,103),
    ENTRY(KOGA,"Koga",LEADER_KOGA,SPEED,TM06,110,89,49,42),
    ENTRY(SABRINA,"Sabrina",LEADER_SABRINA,SPATK,TM29,65,97,122,80),
    ENTRY(BLAINE,"Blaine",LEADER_BLAINE,SPATK,TM38,59,78,38,126,136),
    ENTRY(VIRIDIAN,"Giovanni - Gym",LEADER_GIOVANNI,DEF,TM26,112,51,31,34),
    ENTRY(HIDEOUT,"Giovanni - Hideout",BOSS_GIOVANNI,HP,TM26,53,95,112,115),
    ENTRY(SILPH,"Giovanni - Silph",BOSS_GIOVANNI_2,ATK,NONE,34,31,112,110,53),
    ENTRY(ANNE,"Blue - S.S. Anne",RIVAL_SS_ANNE_SQUIRTLE,SPEED,FULL_RESTORE,9,18,65,20),
    ENTRY(BLUE_SILPH,"Blue - Silph",RIVAL_SILPH_SQUIRTLE,SPATK,FULL_RESTORE,9,18,65,59,103,130),
    ENTRY(LORELEI,"Lorelei",ELITE_FOUR_LORELEI,SPDEF,TM13,131,87,91,124,80),
    ENTRY(BRUNO,"Bruno",ELITE_FOUR_BRUNO,ATK,HM04,68,95,106,107),
    ENTRY(AGATHA,"Agatha",ELITE_FOUR_AGATHA,SPDEF,TM30,94,42,24,110),
    ENTRY(LANCE,"Lance",ELITE_FOUR_LANCE,ATK,HM02,149,130,142,6),
    ENTRY(KOICHI,"Koichi",BLACK_BELT_KOICHI,ATK,TM31,106,107,68,57),
    ENTRY(SLEEPER,"Snorlax",FISHERMAN_DALE,HP,POKE_FLUTE,143),
    ENTRY(GHOST_BOSS,"Marowak Ghost",PSYCHIC_JOHAN,DEF,MAX_REVIVE,105,94,92,93),
    ENTRY(PROF_OAK,"Oak",PKMN_PROF_PROF_OAK,HP,FULL_HEAL,0),
    ENTRY(ACE_M,"Samuel",COOLTRAINER_SAMUEL,ATK,REVIVE,149,143,68,128,121),
    ENTRY(ACE_F,"Mary",COOLTRAINER_MARY,SPDEF,REVIVE,65,131,135,103,94),
    ENTRY(BIRDS,"Legendary birds",BIRD_KEEPER_SEBASTIAN,SPATK,FULL_RESTORE,144,145,146),
    ENTRY(CHAMPION,"Champion Blue",CHAMPION_FIRST_SQUIRTLE,SPEED,FULL_RESTORE,18,65,112,59,103,9),
    ENTRY(FINAL_BOSS,"Mewtwo",SCIENTIST_TED,SPATK,MASTER_BALL,150),
    #include "johto_rosters.h"
    #include "hoenn_rosters.h"
};
#undef ENTRY

// Relative weights in pool order, based on FireRed party counts grouped by
// evolution line. Ordinary rows total 100. The Eevee branches split one share.
static const u8 sFamilyWeights[KOICHI + 1][10] =
{
    [BUG_CATCHER] = {41, 40, 4, 9, 3, 3},
    [HIKER] = {42, 22, 4, 16, 4, 4, 4, 2, 2},
    [LASS] = {12, 5, 24, 20, 24, 9, 3, 3},
    [SCIENTIST] = {30, 28, 8, 25, 3, 3, 3},
    [TEAM_ROCKET] = {29, 11, 33, 13, 10, 4},
    [COOLTRAINER] = {17, 17, 30, 10, 5, 5, 10, 2, 2, 2},
    [BIKER] = {31, 59, 5, 5},
    [SWIMMER] = {10, 14, 13, 16, 14, 22, 5, 4, 2},
    [PSYCHIC] = {27, 14, 40, 5, 14},
    [BIRD_KEEPER] = {36, 41, 13, 6, 4},
    [BLACK_BELT] = {40, 40, 10, 10},
    [FISHERMAN] = {22, 46, 9, 4, 5, 12, 2},

    // Boss weights apply after the guaranteed ace (both Hitmons for Koichi).
    [BROCK] = {0, 80, 10, 10},
    [MISTY] = {60, 10, 10, 10},
    [SURGE] = {40, 45, 10, 5},
    [ERIKA] = {0, 45, 45, 10},
    [KOGA] = {50, 35, 8, 7},
    [SABRINA] = {40, 10, 40, 10},
    [BLAINE] = {35, 45, 8, 7, 5},
    [VIRIDIAN] = {25, 25, 25, 25},
    [HIDEOUT] = {0, 11, 11, 11},
    [SILPH] = {0, 40, 40, 10, 10},
    [ANNE] = {0, 11, 11, 11},
    [BLUE_SILPH] = {0, 11, 11, 11, 11},
    [LORELEI] = {0, 11, 11, 11, 11},
    [BRUNO] = {0, 22, 11, 11},
    [AGATHA] = {44, 24, 24, 8},
    [LANCE] = {44, 24, 24, 8},
    [KOICHI] = {0, 0, 50, 50},
};

static const u16 *const sTrainers[] =
{
#include "trainers.inc"
};

// Indexed by Kanto number. A missing entry is a base form.
// These limits govern generated encounters and offers only.
// A zero bossLevel uses the ordinary threshold.
struct Stage { u8 previous, level, bossLevel; };
static const struct Stage sStage[152] =
{
    [2]={1,16}, [3]={2,32}, [5]={4,16}, [6]={5,36}, [8]={7,16}, [9]={8,36},
    [11]={10,7}, [12]={11,10}, [14]={13,7}, [15]={14,10}, [17]={16,18}, [18]={17,36},
    [20]={19,20}, [22]={21,20}, [24]={23,22}, [28]={27,22},
    [30]={29,16}, [33]={32,16},
    [42]={41,22}, [44]={43,21},
    [47]={46,24}, [49]={48,31}, [51]={50,26}, [53]={52,28}, [55]={54,33},
    [57]={56,28}, [61]={60,25}, [64]={63,16},
    [67]={66,28}, [70]={69,21},
    [73]={72,30}, [75]={74,25}, [78]={77,40}, [80]={79,37},
    [82]={81,30}, [85]={84,31}, [87]={86,34}, [89]={88,38},
    [93]={92,25}, [97]={96,26}, [99]={98,28}, [101]={100,30},
    [105]={104,28}, [110]={109,35}, [112]={111,42},
    [117]={116,32}, [119]={118,33}, [130]={129,20},
    [139]={138,40}, [141]={140,40},
    [148]={147,30}, [149]={148,55},

    // Trade evolutions.
    [SPECIES_ALAKAZAM] = {SPECIES_KADABRA, 30, 25},
    [SPECIES_MACHAMP] = {SPECIES_MACHOKE, 35, 30},
    [SPECIES_GOLEM] = {SPECIES_GRAVELER, 32, 28},
    [SPECIES_GENGAR] = {SPECIES_HAUNTER, 35, 30},

    // Stone evolutions, grouped by Gen 3 strength and moves available on arrival.
    [SPECIES_WIGGLYTUFF] = {SPECIES_JIGGLYPUFF, 25, 18},
    [SPECIES_RAICHU] = {SPECIES_PIKACHU, 30, 22},
    [SPECIES_CLEFABLE] = {SPECIES_CLEFAIRY, 30, 22},
    [SPECIES_NIDOQUEEN] = {SPECIES_NIDORINA, 32, 25},
    [SPECIES_NIDOKING] = {SPECIES_NIDORINO, 32, 25},
    [SPECIES_VILEPLUME] = {SPECIES_GLOOM, 32, 25},
    [SPECIES_POLIWRATH] = {SPECIES_POLIWHIRL, 32, 25},
    [SPECIES_VICTREEBEL] = {SPECIES_WEEPINBELL, 32, 25},
    [SPECIES_NINETALES] = {SPECIES_VULPIX, 35, 25},
    [SPECIES_FLAREON] = {SPECIES_EEVEE, 35, 25},
    [SPECIES_CLOYSTER] = {SPECIES_SHELLDER, 38, 30},
    [SPECIES_EXEGGUTOR] = {SPECIES_EXEGGCUTE, 38, 30},
    [SPECIES_VAPOREON] = {SPECIES_EEVEE, 38, 28},
    [SPECIES_JOLTEON] = {SPECIES_EEVEE, 38, 28},
    [SPECIES_ARCANINE] = {SPECIES_GROWLITHE, 40, 30},
    [SPECIES_STARMIE] = {SPECIES_STARYU, 40, 28},
};
