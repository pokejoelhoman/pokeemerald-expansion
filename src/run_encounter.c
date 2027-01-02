#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "data.h"
#include "move.h"
#include "item.h"
#include "party_menu.h"
#include "random.h"
#include "trainer_util.h"
#include "run_hoenn.h"
#include "constants/items.h"
#include "constants/trainers.h"
#include "data/run/kanto.h"
#include "data/run/boss_moves.h"
#include "data/run/kanto_power.h"
#include "data/run/natures.h"
#include "data/run/hoenn_species.h"
#include "data/run/hoenn_trainers.h"
#include "data/run/hoenn_bosses.h"
#include "data/run/hoenn_finale.h"
#include "data/run/johto_trainers.h"
#include "data/run/johto_bosses.h"
#include "data/run/johto_finale.h"

EWRAM_DATA u16 gRunTrainer = 0;
EWRAM_DATA u8 gRunOpponent = 0;
EWRAM_DATA struct Pokemon gRunOffers[3] = {};
EWRAM_DATA u16 gRunItems[3] = {};
EWRAM_DATA u16 gRunBerry = ITEM_NONE;
static EWRAM_DATA rng_value_t sRandom = RNG_VALUE_EMPTY;

static u32 Roll(u32 count)
{
    // LocalRandom is stubbed to zero by the battle test runner.
#if TESTING
    u32 value = _SFC32_Next(&sRandom) >> 16;
#else
    u32 value = LocalRandom(&sRandom);
#endif
    return (value * count) >> 16;
}

// Reject the incomplete last bucket for equally likely indices.
static u32 UniformRoll(u32 count)
{
    u32 value;
    do
        value = Roll(65536);
    while (value >= 65536 - 65536 % count);
    return value % count;
}

// Only base species occupy recruitment slots, including Castform and Deoxys.
bool32 RunHoennCanRecruit(u32 species, u32 level)
{
    return species < ARRAY_COUNT(gHoennSpecies) && gHoennSpecies[species].pool == HOENN_STANDARD
        && level >= gHoennSpecies[species].level;
}

static u32 PreviousStage(u32 species)
{
    if (RunIsHoenn())
        return species < ARRAY_COUNT(gHoennSpecies) ? gHoennSpecies[species].previous : SPECIES_NONE;
    if (RunIsJohto())
        return species <= SPECIES_CELEBI ? gJohtoSpecies[species].previous : SPECIES_NONE;
    return species < ARRAY_COUNT(sStage) ? sStage[species].previous : SPECIES_NONE;
}

void RunRecordDeclined(u32 chosen)
{
    if (RunIsHoenn() || RUN.phase != RUN_RECRUIT)
        return;

    // Reservoir sampling keeps six equally likely individuals without storing
    // the full history. A confirmed skip passes an index past the last offer.
    sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0xA24BAED5));
    for (u32 i = 0; i < ARRAY_COUNT(gRunOffers); i++)
    {
        if (i == chosen)
            continue;
        if (RunIsJohto())
        {
            u32 species = GetMonData(&gRunOffers[i], MON_DATA_SPECIES);
            if (species > SPECIES_CELEBI || !gJohtoSpecies[species].pool)
                continue; // Includes Celebi and the three roaming beasts.
        }
        u32 slot = RUN.declinedCount++;
        if (slot >= PARTY_SIZE)
            slot = UniformRoll(RUN.declinedCount);
        if (slot < PARTY_SIZE)
        {
            struct Pokemon *mon = &gRunOffers[i];
            RUN.oakTeam[slot] = (struct OakPartner){
                .species = GetMonData(mon, MON_DATA_SPECIES),
                .personality = GetMonData(mon, MON_DATA_PERSONALITY),
                .ivs = GetMonData(mon, MON_DATA_IVS),
                .shiny = GetMonData(mon, MON_DATA_IS_SHINY),
                .item = GetMonData(mon, MON_DATA_HELD_ITEM),
            };
        }
    }
}

static u32 OakEvolution(u32 species)
{
    if (RunIsJohto())
    {
        // Babies can evolve backwards in Dex order. Pick only direct children.
        for (;;)
        {
            u8 children[5]; // Eevee has the most branches.
            u32 count = 0;
            for (u32 next = 1; next <= SPECIES_CELEBI; next++)
                if (gJohtoSpecies[next].previous == species && species != SPECIES_NONE)
                    children[count++] = next;
            if (!count)
                return species;
            species = children[UniformRoll(count)];
        }
    }
    static const u8 eeveelutions[] = {SPECIES_VAPOREON, SPECIES_JOLTEON, SPECIES_FLAREON};
    if (species == SPECIES_EEVEE)
        return eeveelutions[UniformRoll(ARRAY_COUNT(eeveelutions))];

    // In the Kanto stage table each evolution follows its predecessor in Dex order.
    for (u32 next = species + 1; next <= SPECIES_MEW; next++)
        if (sStage[next].previous == species)
            species = next;
    return species;
}

const struct RunSpecialData gRunSpecials[SPECIAL_COUNT] =
{
    [SPECIAL_NONE] = {0},
    [SPECIAL_PIKA] = {
        .species = SPECIES_PIKACHU_ASH, .nickname = COMPOUND_STRING("Pika!"),
        .nature = NATURE_TIMID, .item = ITEM_LIGHT_BALL,
        .moves = {MOVE_THUNDERBOLT, MOVE_QUICK_ATTACK, MOVE_GROWL, MOVE_TAIL_WHIP},
        .trainer = COMPOUND_STRING("Ash"), .portrait = TRAINER_PIC_RED,
    },
    [SPECIAL_GOLDIE] = {
        .species = SPECIES_MAGIKARP_GOLD, .nickname = COMPOUND_STRING("Goldie"),
        .nature = NATURE_ADAMANT, .shiny = TRUE, .item = ITEM_MYSTIC_WATER,
        .moves = {MOVE_DRAGON_DANCE, MOVE_THRASH, MOVE_SPLASH},
        .trainer = COMPOUND_STRING("Salesman"), .portrait = TRAINER_PIC_FISHERMAN_FRLG,
        .support = {SPECIES_MAGIKARP, SPECIES_MAGIKARP, SPECIES_MAGIKARP, SPECIES_GYARADOS},
    },
    [SPECIAL_DOODLES] = {
        .species = SPECIES_JIGGLYPUFF_MARKER, .nickname = COMPOUND_STRING("Doodles"),
        .nature = NATURE_BOLD, .item = ITEM_SILK_SCARF,
        .moves = {MOVE_SING, MOVE_DOUBLE_SLAP},
    },
    [SPECIAL_PINKY] = {
        .species = SPECIES_BUTTERFREE_PINK, .nickname = COMPOUND_STRING("Pinky"),
        .nature = NATURE_TIMID, .shiny = TRUE, .item = ITEM_SILVER_POWDER,
        .moves = {MOVE_PSYCHIC, MOVE_SLEEP_POWDER, MOVE_STUN_SPORE, MOVE_GUST},
        .trainer = COMPOUND_STRING("Butterfree"), .portrait = TRAINER_PIC_RUN_BUTTERFREE,
        .support = {SPECIES_BUTTERFREE},
    },
    [SPECIAL_SHADES] = {
        .species = SPECIES_SQUIRTLE_SQUAD, .nickname = COMPOUND_STRING("Shades"),
        .nature = NATURE_MODEST, .item = ITEM_BLACK_GLASSES,
        .moves = {MOVE_HYDRO_PUMP, MOVE_BITE, MOVE_WATER_GUN, MOVE_WITHDRAW},
        .trainer = COMPOUND_STRING("Squirtle"), .portrait = TRAINER_PIC_RUN_SQUIRTLE,
        .support = {SPECIES_SQUIRTLE, SPECIES_SQUIRTLE, SPECIES_SQUIRTLE},
    },
    [SPECIAL_PUKA] = {
        .species = SPECIES_PIKACHU_PUKA, .nickname = COMPOUND_STRING("Puka"),
        .nature = NATURE_TIMID, .item = ITEM_MAGNET,
        .moves = {MOVE_SURF, MOVE_THUNDERBOLT, MOVE_AGILITY, MOVE_QUICK_ATTACK},
        .trainer = COMPOUND_STRING("Victor"), .portrait = TRAINER_PIC_SWIMMER_M_FRLG,
    },
    [SPECIAL_JOKESTER] = {
        .species = SPECIES_HAUNTER_JOKER, .nickname = COMPOUND_STRING("Jokester"),
        .nature = NATURE_TIMID, .item = ITEM_SPELL_TAG,
        .moves = {MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY, MOVE_CURSE, MOVE_HYPNOSIS},
    },
    [SPECIAL_CHAMP] = {
        .species = SPECIES_PRIMEAPE_CHAMP, .nickname = COMPOUND_STRING("Champ"),
        .nature = NATURE_JOLLY, .item = ITEM_BLACK_BELT,
        .moves = {MOVE_CROSS_CHOP, MOVE_KARATE_CHOP, MOVE_ROCK_SLIDE, MOVE_SEISMIC_TOSS},
        .trainer = COMPOUND_STRING("Anthony"), .portrait = TRAINER_PIC_BLACK_BELT_FRLG,
        .support = {SPECIES_HITMONCHAN},
    },
    [SPECIAL_COLOSSUS] = {
        .species = SPECIES_TENTACRUEL_GIANT, .nickname = COMPOUND_STRING("Colossus"),
        .nature = NATURE_BOLD, .item = ITEM_MYSTIC_WATER,
        .moves = {MOVE_GIGA_DRAIN, MOVE_BARRIER, MOVE_WATER_PULSE, MOVE_ACID},
        .trainer = COMPOUND_STRING("Tentacruel"), .portrait = TRAINER_PIC_RUN_TENTACRUEL,
        .support = {SPECIES_TENTACOOL, SPECIES_TENTACOOL},
    },
    [SPECIAL_PRIMORDIAL] = {
        .species = SPECIES_AERODACTYL_ANCIENT, .nickname = COMPOUND_STRING("Primordial"),
        .nature = NATURE_JOLLY, .item = ITEM_HARD_STONE,
        .moves = {MOVE_ANCIENT_POWER, MOVE_BITE, MOVE_SECRET_POWER, MOVE_WING_ATTACK},
        .trainer = COMPOUND_STRING("Aerodactyl"), .portrait = TRAINER_PIC_RUN_AERODACTYL,
        .support = {SPECIES_OMASTAR, SPECIES_KABUTOPS},
    },
    [SPECIAL_BUBBLES] = {
        .species = SPECIES_MEW_BUBBLE, .nickname = COMPOUND_STRING("Bubbles"),
        .nature = NATURE_MODEST, .shiny = TRUE, .item = ITEM_TWISTED_SPOON,
        .moves = {MOVE_BUBBLE, MOVE_BUBBLE_BEAM, MOVE_WATER_PULSE, MOVE_PROTECT},
    },
    [SPECIAL_HOTHEAD] = {
        .species = SPECIES_CHARIZARD_LAZY, .nickname = COMPOUND_STRING("Hothead"),
        .nature = NATURE_NAIVE, .item = ITEM_CHARCOAL, .extraLevels = 5,
        .moves = {MOVE_FIRE_BLAST, MOVE_EARTHQUAKE, MOVE_WING_ATTACK, MOVE_SLASH},
    },
    [SPECIAL_SMILEY] = {
        .species = SPECIES_DITTO_SMILEY, .nickname = COMPOUND_STRING("Smiley"),
        .nature = NATURE_RELAXED, .item = ITEM_LEFTOVERS,
        .moves = {MOVE_TRANSFORM},
    },
    [SPECIAL_ROCKET] = {
        .species = SPECIES_MEOWTH_ROCKET, .nickname = COMPOUND_STRING("Dat's Right!"),
        .nature = NATURE_ADAMANT, .item = ITEM_AMULET_COIN,
        .moves = {MOVE_PAY_DAY, MOVE_FAKE_OUT, MOVE_BITE, MOVE_GROWL},
        .trainer = COMPOUND_STRING("James"), .portrait = TRAINER_PIC_ROCKET_GRUNT_M_FRLG,
        .support = {SPECIES_EKANS, SPECIES_KOFFING},
    },
    [SPECIAL_CLONES] = {
        .species = SPECIES_VENUSAUR_CLONE, .nickname = COMPOUND_STRING("Venusaur2"),
        .nature = NATURE_MODEST, .item = ITEM_MIRACLE_SEED,
        .moves = {MOVE_FRENZY_PLANT, MOVE_GIGA_DRAIN, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED},
        .trainer = COMPOUND_STRING("Mewtwo"), .portrait = TRAINER_PIC_RUN_MEWTWO,
    },
    [SPECIAL_MISSINGNO] = {
        .species = SPECIES_MISSINGNO, .nickname = COMPOUND_STRING("MISSINGNO."),
        .nature = NATURE_NAUGHTY, .item = ITEM_RARE_CANDY,
        .moves = {MOVE_WATER_GUN, MOVE_WATER_GUN, MOVE_SKY_ATTACK, MOVE_TRI_ATTACK},
    },
    [SPECIAL_QUAGGY] = {
        .species = SPECIES_QUAGSIRE_QUAGGY, .nickname = COMPOUND_STRING("Quaggy"), .floor = 14,
        .nature = NATURE_RELAXED, .item = ITEM_LEFTOVERS,
        .moves = {MOVE_RECOVER, MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_ICE_BEAM},
    },
    [SPECIAL_PICASSO] = {
        .species = SPECIES_SMEARGLE_PICASSO, .nickname = COMPOUND_STRING("Picasso"), .floor = 11,
        .nature = NATURE_TIMID, .item = ITEM_LEFTOVERS, .shiny = TRUE,
        .trainer = COMPOUND_STRING("Jack"), .portrait = TRAINER_PIC_PAINTER_FRLG,
        .support = {SPECIES_SMEARGLE, SPECIES_SMEARGLE},
        .moves = {MOVE_SPORE, MOVE_STEALTH_ROCK, MOVE_SPIKES, MOVE_STICKY_WEB},
    },
    [SPECIAL_SAPLING] = {
        .species = SPECIES_HERACROSS_SAPLING, .nickname = COMPOUND_STRING("Sapling"), .floor = 11,
        .nature = NATURE_JOLLY, .item = ITEM_SILVER_POWDER,
        .trainer = COMPOUND_STRING("Wade"), .portrait = TRAINER_PIC_BUG_CATCHER_FRLG,
        .support = {SPECIES_SCYTHER, SPECIES_PINSIR},
        .moves = {MOVE_MEGAHORN, MOVE_BRICK_BREAK, MOVE_ROCK_SLIDE, MOVE_SAP_DRAIN},
    },
    [SPECIAL_HOUDINI] = {
        .species = SPECIES_NOCTOWL_HOUDINI, .nickname = COMPOUND_STRING("Houdini"), .floor = 8,
        .nature = NATURE_MODEST, .item = ITEM_TWISTED_SPOON, .shiny = TRUE,
        .moves = {MOVE_HYPNOSIS, MOVE_DREAM_EATER, MOVE_PSYCHIC, MOVE_REFLECT},
    },
    [SPECIAL_RUDOLPH] = {
        .species = SPECIES_STANTLER_RUDOLPH, .nickname = COMPOUND_STRING("Rudolph"), .floor = 11,
        .nature = NATURE_NAUGHTY, .item = ITEM_SILK_SCARF, .shiny = TRUE,
        .moves = {MOVE_DOUBLE_EDGE, MOVE_HYPNOSIS, MOVE_PSYCHIC, MOVE_JUMP_KICK},
    },
    [SPECIAL_MILKSHAKE] = {
        .species = SPECIES_MILTANK_MILKSHAKE, .nickname = COMPOUND_STRING("Milkshake"), .floor = 8,
        .nature = NATURE_ADAMANT, .item = ITEM_SILK_SCARF,
        .moves = {MOVE_ROLLOUT, MOVE_ATTRACT, MOVE_MILK_DRINK, MOVE_BODY_SLAM},
    },
    [SPECIAL_SHUCKIE] = {
        .species = SPECIES_SHUCKLE_SHUCKIE, .nickname = COMPOUND_STRING("Shuckie"), .floor = 14,
        .nature = NATURE_BRAVE, .item = ITEM_LEFTOVERS,
        .moves = {MOVE_GYRO_BALL, MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_PROTECT},
    },
    [SPECIAL_SANTA] = {
        .species = SPECIES_DELIBIRD_SANTA, .nickname = COMPOUND_STRING("Santa"), .floor = 17,
        .nature = NATURE_NAIVE, .item = ITEM_NEVER_MELT_ICE,
        .moves = {MOVE_PRESENT, MOVE_ICE_BEAM, MOVE_FLY, MOVE_EXTREME_SPEED},
    },
    [SPECIAL_WOBBA] = {
        .species = SPECIES_WOBBUFFET_WOBBA, .nickname = COMPOUND_STRING("Wobba!"), .floor = 14,
        .nature = NATURE_BOLD, .item = ITEM_LEFTOVERS,
        .trainer = COMPOUND_STRING("James"), .portrait = TRAINER_PIC_ROCKET_GRUNT_M_FRLG,
        .support = {SPECIES_ARBOK, SPECIES_WEEZING},
        .moves = {MOVE_COUNTER, MOVE_MIRROR_COAT, MOVE_ENCORE, MOVE_DESTINY_BOND},
    },
    [SPECIAL_JOEY] = {
        .species = SPECIES_RATTATA_JOEY, .nickname = COMPOUND_STRING("Top 1%"), .floor = 17,
        .nature = NATURE_JOLLY, .item = ITEM_SILK_SCARF, .shiny = TRUE, .fixedLevel = 16,
        .trainer = COMPOUND_STRING("Joey"), .portrait = TRAINER_PIC_YOUNGSTER_FRLG,
        .moves = {MOVE_HYPER_FANG, MOVE_EXTREME_SPEED, MOVE_SHADOW_BALL, MOVE_SUPER_FANG},
    },
    [SPECIAL_AMPHY] = {
        .species = SPECIES_AMPHAROS_AMPHY, .nickname = COMPOUND_STRING("Amphy"), .floor = 20,
        .nature = NATURE_MODEST, .item = ITEM_MAGNET,
        .trainer = COMPOUND_STRING("Jasmine"), .portrait = TRAINER_PIC_JOHTO_JASMINE,
        .support = {SPECIES_STEELIX},
        .moves = {MOVE_ZAP_CANNON, MOVE_THUNDER, MOVE_FIRE_PUNCH, MOVE_TAIL_GLOW},
    },
    [SPECIAL_KENYA] = {
        .species = SPECIES_SPEAROW_KENYA, .nickname = COMPOUND_STRING("Kenya"), .floor = 5,
        .nature = NATURE_JOLLY, .item = ITEM_SHARP_BEAK,
        .trainer = COMPOUND_STRING("Webster"), .portrait = TRAINER_PIC_JOHTO_OFFICER,
        .moves = {MOVE_U_TURN, MOVE_DRILL_PECK, MOVE_QUICK_ATTACK, MOVE_STEEL_WING},
    },
    [SPECIAL_PEBBLES] = {
        .species = SPECIES_LARVITAR_PEBBLES, .nickname = COMPOUND_STRING("Pebbles"), .floor = 5,
        .nature = NATURE_ADAMANT, .item = ITEM_SOFT_SAND,
        .moves = {MOVE_DRAGON_DANCE, MOVE_ROCK_SLIDE, MOVE_DIG, MOVE_BITE},
    },
    [SPECIAL_ONE_PUNCH] = {
        .species = SPECIES_LEDIAN_ONE_PUNCH, .nickname = COMPOUND_STRING("One Punch"), .floor = 20,
        .nature = NATURE_NAIVE, .item = ITEM_BLACK_BELT, .shiny = TRUE,
        .trainer = COMPOUND_STRING("Ken"), .portrait = TRAINER_PIC_BLACK_BELT_FRLG,
        .support = {SPECIES_HITMONCHAN},
        .moves = {MOVE_MACH_PUNCH, MOVE_FIRE_PUNCH, MOVE_ICE_PUNCH, MOVE_THUNDER_PUNCH},
    },
    [SPECIAL_ALPH] = {
        .species = SPECIES_UNOWN_ALPH, .nickname = COMPOUND_STRING("Question"), .floor = 23,
        .nature = NATURE_HARDY, .item = ITEM_TWISTED_SPOON, .shiny = TRUE,
        .trainer = COMPOUND_STRING("Foster"), .portrait = TRAINER_PIC_RUIN_MANIAC_FRLG,
        .support = {SPECIES_UNOWN, SPECIES_UNOWN_L, SPECIES_UNOWN_P, SPECIES_UNOWN_H},
        .moves = {MOVE_HIDDEN_POWER, MOVE_PSYCHIC, MOVE_CALM_MIND, MOVE_RECOVER},
    },
    [SPECIAL_OMELETTE] = {
        .species = SPECIES_TOGEPI_OMELETTE, .nickname = COMPOUND_STRING("Omelette"), .floor = 2,
        .nature = NATURE_ADAMANT, .item = ITEM_SILK_SCARF, .shiny = TRUE, .fixedLevel = 12,
        .moves = {MOVE_EGG_BOMB, MOVE_BARRAGE, MOVE_SOFT_BOILED, MOVE_SHADOW_BALL},
    },
    [SPECIAL_TIPSY] = {
        .species = SPECIES_SPINDA_TIPSY, .nickname = COMPOUND_STRING("Tipsy"), .floor = 8,
        .nature = NATURE_BRAVE, .item = ITEM_SILK_SCARF, .shiny = TRUE,
        .moves = {MOVE_SUPERPOWER, MOVE_OVERHEAT, MOVE_TEETER_DANCE, MOVE_FACADE},
    },
    [SPECIAL_INCOGNITO] = {
        .species = SPECIES_KECLEON_INCOGNITO, .nickname = COMPOUND_STRING("Incognito"), .floor = 8,
        .nature = NATURE_BRAVE, .item = ITEM_LEFTOVERS,
        .moves = {MOVE_SHADOW_BALL, MOVE_BRICK_BREAK, MOVE_THUNDERBOLT, MOVE_ICE_BEAM},
    },
    [SPECIAL_PEEKO] = {
        .species = SPECIES_WINGULL_PEEKO, .nickname = COMPOUND_STRING("Peeko"), .floor = 5,
        .nature = NATURE_MODEST, .item = ITEM_MYSTIC_WATER,
        .trainer = COMPOUND_STRING("Grunt"), .portrait = TRAINER_PIC_AQUA_GRUNT_M,
        .support = {SPECIES_POOCHYENA},
        .moves = {MOVE_WATER_PULSE, MOVE_WING_ATTACK, MOVE_MIST, MOVE_QUICK_ATTACK},
    },
    [SPECIAL_MUDKIPZ] = {
        .species = SPECIES_MUDKIP_MUDKIPZ, .nickname = COMPOUND_STRING("Mudkipz"), .floor = 5,
        .nature = NATURE_QUIET, .item = ITEM_SOFT_SAND,
        .moves = {MOVE_MUD_SHOT, MOVE_WATER_PULSE, MOVE_ICE_BEAM, MOVE_PROTECT},
    },
    [SPECIAL_RATING] = {
        .species = SPECIES_WAILORD_RATING, .nickname = COMPOUND_STRING("7.8/10"), .floor = 23,
        .nature = NATURE_MODEST, .item = ITEM_MYSTIC_WATER,
        .moves = {MOVE_WATER_SPOUT, MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST},
    },
    [SPECIAL_BRAILLE] = {
        .species = SPECIES_RELICANTH_BRAILLE, .nickname = COMPOUND_STRING("Braille"), .floor = 23,
        .nature = NATURE_ADAMANT, .item = ITEM_HARD_STONE, .shiny = TRUE,
        .trainer = COMPOUND_STRING("Ruins"), .portrait = TRAINER_PIC_RUIN_MANIAC,
        .support = {SPECIES_WAILORD},
        .moves = {MOVE_HEAD_SMASH, MOVE_DOUBLE_EDGE, MOVE_EARTHQUAKE, MOVE_REST},
    },
    [SPECIAL_SECRET] = {
        .species = SPECIES_EXPLOUD_SECRET, .nickname = COMPOUND_STRING("Keep Quiet"), .floor = 20,
        .nature = NATURE_BRAVE, .item = ITEM_SILK_SCARF,
        .trainer = COMPOUND_STRING("Base Ace"), .portrait = TRAINER_PIC_COOLTRAINER_M,
        .support = {SPECIES_BRELOOM, SPECIES_MANECTRIC},
        .moves = {MOVE_SECRET_POWER, MOVE_HYPER_VOICE, MOVE_SHADOW_BALL, MOVE_FLAMETHROWER},
    },
    [SPECIAL_SMOKEY] = {
        .species = SPECIES_TORKOAL_SMOKEY, .nickname = COMPOUND_STRING("Smokey"), .floor = 11,
        .nature = NATURE_BOLD, .item = ITEM_CHARCOAL,
        .moves = {MOVE_FLAMETHROWER, MOVE_BODY_SLAM, MOVE_IRON_DEFENSE, MOVE_YAWN},
    },
    [SPECIAL_TWIG] = {
        .species = SPECIES_GROVYLE_TWIG, .nickname = COMPOUND_STRING("Twig"), .floor = 14,
        .nature = NATURE_HASTY, .item = ITEM_SCOPE_LENS,
        .moves = {MOVE_LEAF_BLADE, MOVE_SLASH, MOVE_DRAGON_CLAW, MOVE_QUICK_ATTACK},
    },
    [SPECIAL_DREAMER] = {
        .species = SPECIES_BAGON_DREAMER, .nickname = COMPOUND_STRING("Dreamer"), .floor = 17,
        .nature = NATURE_JOLLY, .item = ITEM_SHARP_BEAK,
        .moves = {MOVE_FLY, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_DRAGON_DANCE},
    },
    [SPECIAL_VOLTAGE] = {
        .species = SPECIES_SWELLOW_VOLTAGE, .nickname = COMPOUND_STRING("Voltage"), .floor = 20,
        .nature = NATURE_ADAMANT, .item = ITEM_SHARP_BEAK,
        .trainer = COMPOUND_STRING("Ash"), .portrait = TRAINER_PIC_RED,
        .support = {SPECIES_PIKACHU},
        .moves = {MOVE_DOUBLE_EDGE, MOVE_AERIAL_ACE, MOVE_STEEL_WING, MOVE_QUICK_ATTACK},
    },
    [SPECIAL_TILES] = {
        .species = SPECIES_FEEBAS_TILES, .nickname = COMPOUND_STRING("Six Tiles"), .floor = 14,
        .nature = NATURE_BOLD, .item = ITEM_LEFTOVERS, .shiny = TRUE,
        .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST, MOVE_MIRROR_COAT},
    },
    [SPECIAL_MENACE] = {
        .species = SPECIES_ZIGZAGOON_MENACE, .nickname = COMPOUND_STRING("Menace"), .floor = 2,
        .nature = NATURE_ADAMANT, .item = ITEM_SILK_SCARF,
        .moves = {MOVE_EXTREME_SPEED, MOVE_HEADBUTT, MOVE_THIEF, MOVE_SAND_ATTACK},
    },
    [SPECIAL_SURPRISE] = {
        .species = SPECIES_WURMPLE_SURPRISE, .nickname = COMPOUND_STRING("Surprise!"), .floor = 2,
        .nature = NATURE_MODEST, .item = ITEM_SILVER_POWDER, .shiny = TRUE,
        .moves = {MOVE_BUG_BITE, MOVE_POISON_STING, MOVE_STRING_SHOT, MOVE_HARDEN},
    },
    [SPECIAL_DOUBLE_A] = {
        .species = SPECIES_PLUSLE_DOUBLE_A, .nickname = COMPOUND_STRING("Double A"), .floor = 11,
        .nature = NATURE_TIMID, .item = ITEM_MAGNET,
        .moves = {MOVE_THUNDERBOLT, MOVE_HELPING_HAND, MOVE_ENCORE, MOVE_WISH},
    },
    [SPECIAL_CLIMATE] = {
        .species = SPECIES_CASTFORM_CLIMATE, .nickname = COMPOUND_STRING("Forecast"), .floor = 17,
        .nature = NATURE_TIMID, .item = ITEM_MYSTIC_WATER,
        .trainer = COMPOUND_STRING("Gale"), .portrait = TRAINER_PIC_SCIENTIST_FRLG,
        .support = {SPECIES_CASTFORM},
        .moves = {MOVE_FLAMETHROWER, MOVE_SURF, MOVE_ICE_BEAM, MOVE_WEATHER_BALL},
    },
};

// These partners share Venusaur2's encounter roll and are never rolled alone.
static const struct RunSpecialData sOtherClones[] = {
    {
        .species = SPECIES_CHARIZARD_CLONE, .nickname = COMPOUND_STRING("Charizard2"),
        .nature = NATURE_NAIVE, .item = ITEM_CHARCOAL,
        .moves = {MOVE_BLAST_BURN, MOVE_FLAMETHROWER, MOVE_WING_ATTACK, MOVE_DRAGON_CLAW},
    },
    {
        .species = SPECIES_BLASTOISE_CLONE, .nickname = COMPOUND_STRING("Blastoise2"),
        .nature = NATURE_MODEST, .item = ITEM_MYSTIC_WATER,
        .moves = {MOVE_HYDRO_CANNON, MOVE_SURF, MOVE_ICE_BEAM, MOVE_BITE},
    },
};

struct TutorEntry
{
    u16 move;
    u8 source, level;
};
#include "data/run/tutors.inc"
#include "data/run/johto_tutors.inc"

static void AddTutorMove(struct Pokemon *mon, struct RunTutorList *list, u32 move, u32 source)
{
    if (!move || (move >= MOVES_COUNT_GEN3 && source != TUTOR_SPECIAL) || list->count >= ARRAY_COUNT(list->moves) || MonKnowsMove(mon, move))
        return;
    for (u32 i = 0; i < list->count; i++)
        if (list->moves[i] == move)
            return;
    list->moves[list->count] = move;
    list->sources[list->count++] = source;
}

void RunTutorMoves(struct Pokemon *mon, struct RunTutorList *list)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    // MissingNo. shares Mew's tutor pool, without extra encounter-only moves.
    if (species == SPECIES_MISSINGNO)
        species = SPECIES_MEW;
    bool32 hoenn = RunIsHoenn();
    u32 base = hoenn ? RunHoennBaseSpecies(species) : GetBaseSpecies(species);
    list->count = 0;
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return;
    bool32 johto = RunIsJohto();
    if (!base || (!hoenn && base > (johto ? SPECIES_CELEBI : SPECIES_MEW)))
        return;

    // Use the actual form for Doodles' extra level-up moves, then walk only
    // its own ancestry (so Eevee's branches never share their attacks).
    for (u32 stage = base; stage; stage = PreviousStage(stage))
    {
        const struct LevelUpMove *moves = GetSpeciesLevelUpLearnset(stage == base ? species : stage);
        for (; moves->move != LEVEL_UP_MOVE_END && moves->level <= level; moves++)
            AddTutorMove(mon, list, moves->move, TUTOR_LEVEL);
    }
    for (u32 stage = base; stage; stage = PreviousStage(stage))
    {
        if (hoenn)
        {
            const struct HoennMoves *moves = RunHoennMoves(stage == base ? species : stage);
            for (const u16 *m = moves->eggs; *m != MOVE_UNAVAILABLE; m++)
                AddTutorMove(mon, list, *m, TUTOR_EGG);
            for (const u16 *m = moves->tutors; *m != MOVE_UNAVAILABLE; m++)
                AddTutorMove(mon, list, *m, TUTOR_NPC);
            continue;
        }
        const struct TutorEntry *entry = johto ? sJohtoTutorExtras[stage] : sTutorExtras[stage];
        for (; entry && entry->move; entry++)
            if (level >= entry->level)
                AddTutorMove(mon, list, entry->move, entry->source);
    }

    if (hoenn)
    {
        if (species == SPECIES_CASTFORM_CLIMATE)
            AddTutorMove(mon, list, MOVE_ROCK_TOMB, TUTOR_SPECIAL);
        if (species == SPECIES_BEAUTIFLY_SURPRISE)
        {
            AddTutorMove(mon, list, MOVE_PSYCHIC, TUTOR_SPECIAL);
            AddTutorMove(mon, list, MOVE_GIGA_DRAIN, TUTOR_SPECIAL);
        }
        if (species == SPECIES_DUSTOX_SURPRISE)
        {
            AddTutorMove(mon, list, MOVE_MOONLIGHT, TUTOR_SPECIAL);
            AddTutorMove(mon, list, MOVE_PROTECT, TUTOR_SPECIAL);
        }
        // The other two HMs (Surf and Waterfall) are boss prizes. Check the
        // current species so a prior stage cannot grant incompatible HMs.
        static const u16 lessons[] = {MOVE_CUT, MOVE_FLY, MOVE_STRENGTH, MOVE_FLASH, MOVE_ROCK_SMASH, MOVE_DIVE};
        for (u32 i = 0; i < ARRAY_COUNT(lessons); i++)
            if (CanLearnTeachableMove(species, lessons[i]))
                AddTutorMove(mon, list, lessons[i], TUTOR_NPC);
    }

    // A special recruit can recover its own starting moves even after evolution.
    if (species != base)
    {
        for (u32 id = 1; id < SPECIAL_COUNT + ARRAY_COUNT(sOtherClones); id++)
        {
            const struct RunSpecialData *special = id < SPECIAL_COUNT ? &gRunSpecials[id] : &sOtherClones[id - SPECIAL_COUNT];
            u32 form = special->species;
            // Boss-only evolution has no native level or item evolution entry.
            if (form == SPECIES_TOGEPI_OMELETTE && species == SPECIES_TOGETIC_OMELETTE)
                form = species;
            if (form == SPECIES_WURMPLE_SURPRISE && (species == SPECIES_CASCOON_SURPRISE || species == SPECIES_DUSTOX_SURPRISE))
                form = SPECIES_CASCOON_SURPRISE;
            while (form && form != species)
            {
                const struct Evolution *next = GetSpeciesEvolutions(form);
                form = next && next->method != EVOLUTIONS_END ? next->targetSpecies : SPECIES_NONE;
            }
            if (form == species)
                for (u32 i = 0; i < MAX_MON_MOVES; i++)
                    AddTutorMove(mon, list, special->moves[i], TUTOR_SPECIAL);
        }
    }
}

// Bits correspond to the two trainer wins in each stage. Only the first
// leads to a wild fight. Older saves used three random bits in this field.
#define FIRST_TRAINER_SLOTS 0x5555

u32 RunSpecialFloor(u32 id)
{
    // The saved floor is already one ahead of the trainer just defeated.
    static const u8 floors[SPECIAL_COUNT] = {
        [SPECIAL_PIKA] = 2, [SPECIAL_GOLDIE] = 5, [SPECIAL_DOODLES] = 5,
        [SPECIAL_PINKY] = 5, [SPECIAL_SHADES] = 8, [SPECIAL_PUKA] = 8,
        [SPECIAL_JOKESTER] = 11, [SPECIAL_CHAMP] = 14, [SPECIAL_COLOSSUS] = 14,
        [SPECIAL_PRIMORDIAL] = 17, [SPECIAL_BUBBLES] = 17, [SPECIAL_HOTHEAD] = 20,
        [SPECIAL_SMILEY] = 11, [SPECIAL_ROCKET] = 5, [SPECIAL_CLONES] = 17, [SPECIAL_MISSINGNO] = 14,
    };
    if (id >= SPECIAL_COUNT)
        return 0;
    return id < SPECIAL_KANTO_END ? floors[id] : gRunSpecials[id].floor;
}

u32 RunCurrentSpecial(void)
{
    if (RUN.phase != RUN_WILD && RUN.phase != RUN_WILD_RECRUIT)
        return SPECIAL_NONE;
    if (!RUN.special || RUN.special >= SPECIAL_COUNT || !gRunSpecials[RUN.special].species)
        return SPECIAL_NONE;
    u32 floor = RunSpecialFloor(RUN.special);
    if (RunIsHoenn())
        return RUN.special >= SPECIAL_JOHTO_END && RUN.floor == floor
            && RUN.hoenn.specialStage == floor / RUN_STAGE_SIZE + 1 && !RunBeastAppearance() ? RUN.special : SPECIAL_NONE;
    if (RunIsJohto())
        return RUN.special >= SPECIAL_KANTO_END && RUN.special < SPECIAL_JOHTO_END && RUN.floor == floor
            && RUN.specialStage == floor / RUN_STAGE_SIZE + 1 && !RunBeastAppearance() ? RUN.special : SPECIAL_NONE;
    if (RUN.special >= SPECIAL_KANTO_END)
        return SPECIAL_NONE;
    // Pending battles and offers from the three-wild schedule keep their slot.
    if (RUN.wildSlots && RUN.wildSlots != FIRST_TRAINER_SLOTS)
    {
        switch (RUN.special)
        {
        case SPECIAL_GOLDIE:
            floor = 3;
            break;
        case SPECIAL_PINKY: case SPECIAL_PUKA: case SPECIAL_JOKESTER:
        case SPECIAL_COLOSSUS: case SPECIAL_BUBBLES:
            floor++;
            break;
        }
    }
    return RUN.floor == floor ? RUN.special : SPECIAL_NONE;
}

static u8 DrawRoamerSlots(u32 reservedStage)
{
    u8 slots = 0;
    u8 available[ARRAY_COUNT(RUN.bosses)];
    u32 count = 0;
    for (u32 i = 0; i < ARRAY_COUNT(available); i++)
        if (i + 1 != reservedStage)
            available[count++] = i;
    for (u32 i = 0; i < 3; i++)
    {
        u32 pick = UniformRoll(count);
        slots |= 1u << available[pick];
        available[pick] = available[--count];
    }
    return slots;
}

// Use separate streams so changes to the special roster never reroll the
// beast, its shiny flag or the chance of getting both in the same run.
static void SeedJohtoWild(void)
{
    // Choose the encounter first. Shared floors must not dilute individual odds.
    if (UniformRoll(4) == 0)
    {
        u8 choices[SPECIAL_JOHTO_END - SPECIAL_KANTO_END];
        u32 count = 0;
        for (u32 id = SPECIAL_KANTO_END; id < SPECIAL_JOHTO_END; id++)
            if (gRunSpecials[id].species)
                choices[count++] = id;
        if (count)
        {
            RUN.special = choices[UniformRoll(count)];
            RUN.specialStage = RunSpecialFloor(RUN.special) / RUN_STAGE_SIZE + 1;
        }
    }
    sRandom = LocalRandomSeed(RUN.seed ^ 0x6C3DA41B);
    if (UniformRoll(4))
        return;
    RUN.beast = 1 + UniformRoll(3);
    RUN.beastShiny = UniformRoll(512) == 0;

    RUN.beastSlots = DrawRoamerSlots(RUN.specialStage);
}

static void SeedHoennWild(void)
{
    // Keep the draw independent of bosses, doubles and the special roll.
    RUN.hoenn.roamerSpecies = SPECIES_NONE;
    RUN.hoenn.roamerSlots = 0;
    RUN.hoenn.roamerShiny = FALSE;
    RUN.hoenn.specialStage = 0;
    if (UniformRoll(4) == 0)
    {
        u8 choices[SPECIAL_COUNT - SPECIAL_JOHTO_END];
        u32 count = 0;
        for (u32 id = SPECIAL_JOHTO_END; id < SPECIAL_COUNT; id++)
            if (gRunSpecials[id].species)
                choices[count++] = id;
        if (count)
        {
            RUN.special = choices[UniformRoll(count)];
            RUN.hoenn.specialStage = RunSpecialFloor(RUN.special) / RUN_STAGE_SIZE + 1;
        }
    }
    sRandom = LocalRandomSeed(RUN.seed ^ 0xDF721953);
    if (UniformRoll(4))
        return;
    RUN.hoenn.roamerSpecies = UniformRoll(2) ? SPECIES_LATIOS : SPECIES_LATIAS;
    RUN.hoenn.roamerShiny = UniformRoll(512) == 0;
    RUN.hoenn.roamerSlots = DrawRoamerSlots(RUN.hoenn.specialStage);
}

static u32 RoamerSlots(void)
{
    return RunIsHoenn() ? RUN.hoenn.roamerSlots : RUN.beastSlots;
}

u32 RunBeastSpecies(void)
{
    if (RunIsHoenn())
        return RUN.hoenn.roamerSpecies;
    if (!RunIsJohto() || !RUN.beast)
        return SPECIES_NONE;
    return SPECIES_RAIKOU + RUN.beast - 1;
}

u32 RunBeastAppearance(void)
{
    if (!RunBeastSpecies() || (RUN.phase != RUN_WILD && RUN.phase != RUN_WILD_RECRUIT)
        || !RunHasWildEncounter(RUN.floor))
        return 0;

    // Derive progress from the saved floor, so a reset cannot advance a sighting.
    u32 bit = 1u << (RUN.floor / RUN_STAGE_SIZE);
    u32 slots = RoamerSlots();
    if (!(slots & bit))
        return 0;
    u32 appearance = 1;
    for (u32 earlier = slots & (bit - 1); earlier; earlier &= earlier - 1)
        appearance++;
    return appearance;
}

void RunSeedWild(void)
{
    sRandom = LocalRandomSeed(RUN.seed ^ 0xB9AC51ED);
    RUN.wildSlots = FIRST_TRAINER_SLOTS;
    RUN.beastSlots = RUN.beast = RUN.beastShiny = RUN.specialStage = 0;
    RUN.special = SPECIAL_NONE;
    if (RunIsJohto())
        SeedJohtoWild();
    else if (RunIsHoenn())
        SeedHoennWild();
    else if (UniformRoll(4) == 0)
        RUN.special = 1 + UniformRoll(SPECIAL_KANTO_END - 1);
}

// Switch old saves at the next numbered win, never during a wild checkpoint.
void RunUpdateWildSchedule(void)
{
    if (RUN.wildSlots != FIRST_TRAINER_SLOTS)
    {
        // Goldie moved later. Don't give a second encounter to a returning player.
        if (RUN.special == SPECIAL_GOLDIE && RUN.floor > 2)
            RUN.special = SPECIAL_NONE;
        RUN.wildSlots = FIRST_TRAINER_SLOTS;
    }
}

bool32 RunHasWildEncounter(u32 nextFloor)
{
    return nextFloor >= 2 && nextFloor < RUN_GAUNTLET && nextFloor % RUN_STAGE_SIZE == 2;
}

static void DrawBosses(u32 first, u32 count)
{
    u8 bag[JB_COUNT > (u32)HB_COUNT ? JB_COUNT : HB_COUNT];
    for (u32 i = 0; i < count; i++)
        bag[i] = first + i;
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        u32 j = UniformRoll(count);
        RUN.bosses[i] = bag[j];
        bag[j] = bag[--count];
    }
}

void RunSeedHoennSchedule(u32 seed)
{
    RUN.seed = seed;
    sRandom = LocalRandomSeed(seed);
    DrawBosses(HB_FIRST, HB_COUNT);

    // Choose five distinct stages after the opener, then one trainer per
    // selected stage. Keep the format rolls independent of the boss pool.
    sRandom = LocalRandomSeed(seed ^ 0x4A21D7B3);
    u32 remaining = HOENN_DOUBLE_COUNT;
    RUN.hoenn.doubleSlots = 0;
    for (u32 stage = 1; stage < ARRAY_COUNT(RUN.bosses); stage++)
    {
        if (UniformRoll(ARRAY_COUNT(RUN.bosses) - stage) < remaining)
        {
            RUN.hoenn.doubleSlots |= 1u << (2 * stage + UniformRoll(2));
            remaining--;
        }
    }
    RunSeedWild();
}

bool32 RunHoennDoubleAt(u32 floor)
{
    if (!RunIsHoenn() || !floor || floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0)
        return FALSE;
    u32 trainer = floor - 1 - floor / RUN_STAGE_SIZE;
    return (RUN.hoenn.doubleSlots & (1u << trainer)) != 0;
}

// Derive the format from the saved floor, including when replaying a boss
// for recruitment. A trainer immediately before a paired boss stays independent.
bool32 RunHoennScheduledDouble(u32 floor)
{
    if (!RunIsHoenn() || !floor || floor > RUN_END)
        return FALSE;
    if (floor < RUN_GAUNTLET && floor % RUN_STAGE_SIZE)
        return RunHoennDoubleAt(floor);
    switch (RunBoss(floor))
    {
    case HB_TATE_LIZA:
    case HB_MAGMA_ADMINS:
    case HB_AQUA_ADMINS:
    case HG_WEATHER:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 HasPair(enum BattleTrainer trainer)
{
    u32 usable = 0;
    for (u32 i = 0; i < gPartiesCount[trainer]; i++)
        if (IsMonValidAndAliveForBattle(&gParties[trainer][i]) && ++usable == 2)
            return TRUE;
    return FALSE;
}

bool32 RunHoennDoubleNext(void)
{
    return RUN.phase != RUN_WILD && RUN.phase != RUN_WILD_RECRUIT
        && RunHoennScheduledDouble(RUN.floor) && HasPair(B_TRAINER_PLAYER);
}

u32 RunTrainerBattleFlags(void)
{
    // One shared opposing party. Multi-trainer flags would partition it and
    // hand control of the player's second slot to a partner.
    u32 flags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;
    if (RunHoennDoubleNext() && HasPair(B_TRAINER_OPPONENT_A))
        flags |= BATTLE_TYPE_DOUBLE;
    return flags;
}

bool32 RunHoennScheduleValid(void)
{
    u32 species = RUN.hoenn.roamerSpecies;
    u32 slots = RUN.hoenn.roamerSlots;
    u32 reserved = RUN.hoenn.specialStage;
    if (RUN.special && (RUN.special < SPECIAL_JOHTO_END || RUN.special >= SPECIAL_COUNT
        || !gRunSpecials[RUN.special].species || reserved != RunSpecialFloor(RUN.special) / RUN_STAGE_SIZE + 1))
        return FALSE;
    if (reserved > ARRAY_COUNT(RUN.bosses) || (reserved && (slots & (1u << (reserved - 1)))))
        return FALSE;
    if (species == SPECIES_NONE)
    {
        if (slots || RUN.hoenn.roamerShiny)
            return FALSE;
    }
    else
    {
        if ((species != SPECIES_LATIAS && species != SPECIES_LATIOS) || RUN.hoenn.roamerShiny > 1)
            return FALSE;
        u32 count = 0;
        for (; slots; slots &= slots - 1)
            count++;
        if (count != 3)
            return FALSE;
    }
    if ((RUN.phase == RUN_WILD || RUN.phase == RUN_WILD_RECRUIT) && !RunHasWildEncounter(RUN.floor))
        return FALSE;
    if (RUN.phase == RUN_WILD_RECRUIT && RunBeastFlees())
        return FALSE;

    u32 seen = 0, doubles = 0;
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        u32 boss = RUN.bosses[i] - HB_FIRST;
        u32 pair = (RUN.hoenn.doubleSlots >> (2 * i)) & 3;
        if (boss >= HB_COUNT || (seen & (1u << boss)) || pair == 3 || (!i && pair))
            return FALSE;
        seen |= 1u << boss;
        doubles += pair != 0;
    }
    return doubles == HOENN_DOUBLE_COUNT && RUN.wildSlots == FIRST_TRAINER_SLOTS;
}

void RunShuffle(void)
{
    if (RunIsHoenn())
    {
        RunSeedHoennSchedule(Random32());
        return;
    }
    RUN.seed = Random32();
    sRandom = LocalRandomSeed(RUN.seed);
    if (RunIsJohto())
    {
        DrawBosses(JB_FIRST, JB_COUNT);
        RunSeedWild();
        return;
    }
    u8 bosses[] = {
        BROCK, MISTY, SURGE, ERIKA, KOGA, SABRINA, BLAINE, VIRIDIAN,
        ANNE, LORELEI, BRUNO, AGATHA, LANCE, KOICHI, SLEEPER, GHOST_BOSS,
    };
    for (u32 i = 0; i < ARRAY_COUNT(RUN.bosses); i++)
    {
        u32 j = Roll(ARRAY_COUNT(bosses) - i);
        u8 id = bosses[j];
        bosses[j] = bosses[ARRAY_COUNT(bosses) - i - 1];
        if (id == VIRIDIAN && Roll(2))
            id = HIDEOUT;
        if (id == ANNE && Roll(2))
            id = BLUE_SILPH;
        RUN.bosses[i] = id;
    }
    RunSeedWild();
}

u32 RunLevel(u32 floor)
{
    // Reference level at battle start, plus the final victory payout.
    static const u8 levels[RUN_END + 2] = {
        0, 5, 7, 10, 12, 14, 17, 19, 21, 24, 26, 28, 31,
        33, 35, 38, 40, 42, 45, 47, 49, 52, 54, 56, 59,
        61, 63, 65, 67, 69, 70, 71,
    };
    return levels[min(floor, RUN_END + 1)];
}

u32 RunXP(u32 floor)
{
    u32 level = RunLevel(floor);
    return level * level * level;
}

void RunApplyBank(struct Pokemon *mon)
{
    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &RUN.evs[i]);
    CalculateMonStats(mon);
}

// Compare attacks on the Gen 3 type split, using this Pokémon's actual stats.
// Scores are relative to an accurate, neutral hit from its better attacking stat.
static u32 BossMoveScore(u32 move, u32 species, u32 attack, u32 spAttack)
{
    u32 power = GetMovePower(move);
    switch (move)
    {
    case MOVE_TRICK: case MOVE_TELEPORT: case MOVE_HELPING_HAND: case MOVE_DREAM_EATER:
    case MOVE_EXPLOSION: case MOVE_SELF_DESTRUCT: case MOVE_HORN_DRILL:
    case MOVE_FISSURE: case MOVE_GUILLOTINE: case MOVE_SHEER_COLD:
        return 0;
    case MOVE_RECOVER: case MOVE_SOFT_BOILED: case MOVE_SYNTHESIS:
    case MOVE_SLEEP_POWDER: case MOVE_SPORE: case MOVE_THUNDER_WAVE:
    case MOVE_LEECH_SEED: case MOVE_DRAGON_DANCE: case MOVE_HYPNOSIS:
        return 95;
    case MOVE_CALM_MIND: return spAttack >= attack ? 88 : 25;
    case MOVE_BULK_UP: return attack >= spAttack ? 88 : 25;
    case MOVE_CONFUSE_RAY: case MOVE_WILL_O_WISP: case MOVE_TOXIC:
    case MOVE_YAWN: case MOVE_LIGHT_SCREEN: case MOVE_REFLECT: case MOVE_STUN_SPORE:
    case MOVE_GLARE: case MOVE_SING: case MOVE_AMNESIA: case MOVE_ACID_ARMOR:
        return 76;
    case MOVE_SMOKESCREEN: case MOVE_SCREECH: case MOVE_AGILITY: case MOVE_HAZE:
        return 52;
    case MOVE_SONIC_BOOM: case MOVE_NIGHT_SHADE: case MOVE_SEISMIC_TOSS:
    case MOVE_DRAGON_RAGE: return 60;
    case MOVE_BARRAGE: case MOVE_FURY_ATTACK: case MOVE_COMET_PUNCH:
    case MOVE_DOUBLE_SLAP: case MOVE_FURY_SWIPES: case MOVE_SPIKE_CANNON:
    case MOVE_ROCK_BLAST: case MOVE_PIN_MISSILE: case MOVE_BULLET_SEED:
        power *= 3;
        break;
    case MOVE_BONEMERANG: case MOVE_DOUBLE_KICK:
        power *= 2;
        break;
    case MOVE_HYPER_BEAM: case MOVE_SOLAR_BEAM:
        power /= 2;
        break;
    }
    if (!power)
        return 22;

    enum Type type = GetMoveType(move);
    u32 stat = gTypesInfo[type].damageCategory == DAMAGE_CATEGORY_PHYSICAL ? attack : spAttack;
    u32 accuracy = GetMoveAccuracy(move);
    if (GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type)
        power = power * 3 / 2;
    else if (stat * 5 < max(attack, spAttack) * 4)
        power /= 2;
    return power * stat * (accuracy ? accuracy : 100) / (100 * max(attack, spAttack));
}

static bool32 InflictsMajorStatus(u32 move)
{
    switch (move)
    {
    case MOVE_TOXIC: case MOVE_WILL_O_WISP: case MOVE_THUNDER_WAVE: case MOVE_GLARE:
    case MOVE_SLEEP_POWDER: case MOVE_POISON_POWDER: case MOVE_STUN_SPORE:
    case MOVE_SPORE: case MOVE_HYPNOSIS: case MOVE_SING: case MOVE_YAWN: case MOVE_POISON_GAS:
        return TRUE;
    default:
        return FALSE;
    }
}

static void SetBossMoves(struct Pokemon *mon, u32 species, u32 level, u32 boss)
{
    if (species == SPECIES_MEWTWO)
    {
        u16 coverage[] = {MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_WATER_PULSE,
                          MOVE_BRICK_BREAK, MOVE_SHADOW_BALL, MOVE_EARTHQUAKE};
        SetMonMoveSlot(mon, MOVE_PSYCHIC, 0);
        // Two special attacks, then one of the remaining five moves.
        for (u32 slot = 1; slot < MAX_MON_MOVES; slot++)
        {
            u32 i = slot - 1;
            u32 j = i + Roll((slot == 3 ? ARRAY_COUNT(coverage) : 4) - i);
            SetMonMoveSlot(mon, coverage[j], slot);
            coverage[j] = coverage[i];
        }
        return;
    }
    if (boss >= ACE_M && boss <= FINAL_BOSS)
    {
        for (u32 i = 0; i < MAX_MON_MOVES; i++)
        {
            const u16 *moves = sFinalMoves[species][i];
            u32 n = 0;
            while (n < ARRAY_COUNT(sFinalMoves[species][i]) && moves[n])
                n++;
            u32 move = moves[Roll(n)];
            if (move == MOVE_MEGAHORN && level < 66)
                move = MOVE_STRENGTH;
            SetMonMoveSlot(mon, move, i);
        }
        return;
    }

    enum { MAX_NATURAL = 48 };
    static const struct { u16 move; u8 level; } johtoMachines[] = {
        {MOVE_MUD_SLAP, 10}, {MOVE_FURY_CUTTER, 10}, {MOVE_ROCK_SMASH, 10},
        {MOVE_SWIFT, 15}, {MOVE_ICY_WIND, 15}, {MOVE_HEADBUTT, 15},
        {MOVE_CURSE, 15}, {MOVE_DRAGON_BREATH, 20}, {MOVE_FLY, 20},
        {MOVE_FIRE_PUNCH, 25}, {MOVE_THUNDER_PUNCH, 25}, {MOVE_ICE_PUNCH, 25},
        {MOVE_WATERFALL, 25}, {MOVE_DYNAMIC_PUNCH, 25}, {MOVE_RETURN, 30},
    };
    u16 pool[MAX_NATURAL + 1 + ARRAY_COUNT(sBossMachines) + ARRAY_COUNT(johtoMachines)];
    u32 count = 0;
    // Earlier stages supply level-up moves for stone evolutions as well.
    for (u32 stage = species; stage; stage = RunIsHoennBoss(boss) ? PreviousStage(stage) : SPECIES_NONE)
    {
        const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(stage);
        for (u32 i = 0; count < MAX_NATURAL && list[i].move != LEVEL_UP_MOVE_END && list[i].level <= level; i++)
            pool[count++] = list[i].move;
    }
    u32 natural = count;
    // Abra's only level-up move is Teleport. Thief is a legal 40-power special hit.
    if (species == SPECIES_ABRA && CanLearnTeachableMove(species, MOVE_THIEF))
        pool[count++] = MOVE_THIEF;
    for (u32 i = 0; i < ARRAY_COUNT(sBossMachines); i++)
        if (level >= sBossMachines[i].level && CanLearnTeachableMove(species, sBossMachines[i].move))
            pool[count++] = sBossMachines[i].move;

    if (RunIsJohtoBoss(boss))
        for (u32 i = 0; i < ARRAY_COUNT(johtoMachines); i++)
            if (level >= johtoMachines[i].level && CanLearnTeachableMove(species, johtoMachines[i].move))
                pool[count++] = johtoMachines[i].move;

    u32 attack = GetMonData(mon, MON_DATA_ATK);
    u32 spAttack = GetMonData(mon, MON_DATA_SPATK);
    u16 chosen[MAX_MON_MOVES] = {};
    u32 slots = 0, machines = 0, attacks = 0;
    // Even the strongest shuffled sets leave a slot for a natural move.
    u32 limit = level < 25 ? 1 : level < 40 ? 2 : 3;
    u32 signatureLevel = RunIsHoennBoss(boss) ? sHoennBossRules[boss - HB_FIRST].signatureLevel
                         : RunIsJohtoBoss(boss) ? sJohtoBossRules[boss - JB_FIRST].signatureLevel
                         : boss < ARRAY_COUNT(sSignatureLevel) ? sSignatureLevel[boss] : 0;
    if (signatureLevel && level >= signatureLevel)
    {
        u32 signature = GetItemTMHMMoveId(gRunOpponents[boss].item);
        if (CanLearnTeachableMove(species, signature))
        {
            chosen[slots++] = signature;
            machines++;
            attacks += GetMovePower(signature) != 0;
        }
    }

    while (slots < MAX_MON_MOVES)
    {
        u32 best = 0, pick = count;
        for (u32 i = 0; i < count; i++)
        {
            u32 move = pool[i];
            if (i >= natural && machines >= limit)
                break;
            u32 score = BossMoveScore(move, species, attack, spAttack);
            // Variable-power Present can score zero even though it is Delibird's only move.
            if (RunIsJohtoBoss(boss) && move == MOVE_PRESENT)
                score = 45;
            if (!score)
                continue;
            if (boss == JB_ARCHER && GetMovePower(move))
                score += 20;
            if (boss == JB_ARIANA && (InflictsMajorStatus(move) || move == MOVE_GIGA_DRAIN
                || move == MOVE_SYNTHESIS || move == MOVE_MOONLIGHT))
                score += 30;
            if (boss == JB_PROTON && (move == MOVE_CONFUSE_RAY || move == MOVE_QUICK_ATTACK
                || move == MOVE_BITE || move == MOVE_THUNDER_WAVE || move == MOVE_SUPERSONIC))
                score += 30;
            bool32 damaging = GetMovePower(move) != 0;
            score += Roll(9) + (i < natural ? 8 : 0);
            if (damaging && !attacks)
                score += 1000;
            else if (damaging && attacks == 1 && score >= 50)
                score += 35;
            for (u32 j = 0; j < slots; j++)
            {
                if (move == chosen[j] || (InflictsMajorStatus(move) && InflictsMajorStatus(chosen[j])))
                    score = 0;
                else if (damaging && GetMovePower(chosen[j]) && GetMoveType(move) == GetMoveType(chosen[j]))
                    score /= 4;
            }
            if (score > best)
            {
                best = score;
                pick = i;
            }
        }
        if (!best)
            break;
        chosen[slots++] = pool[pick];
        machines += pick >= natural;
        attacks += GetMovePower(pool[pick]) != 0;
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, chosen[i], i);
}

static void SetRegularMoves(struct Pokemon *mon, u32 species, u32 level, bool32 strong, bool32 oak, bool32 trainer)
{
    u16 moves[96];
    u32 count = 0;
    if (trainer || (species == SPECIES_SMEARGLE && RunCurrentSpecial() == SPECIAL_PICASSO))
    {
        if (species == SPECIES_SMEARGLE)
        {
            // A plausible Sketch history, with two attacks and two support moves.
            static const u16 sketches[][4][3] = {
                {{MOVE_TACKLE, MOVE_PECK, MOVE_SCRATCH}, {MOVE_EMBER, MOVE_WATER_GUN, MOVE_ABSORB},
                 {MOVE_TAIL_WHIP, MOVE_LEER, MOVE_GROWL}, {MOVE_SAND_ATTACK, MOVE_STRING_SHOT, MOVE_HARDEN}},
                {{MOVE_HEADBUTT, MOVE_WING_ATTACK, MOVE_ROCK_THROW}, {MOVE_BUBBLE_BEAM, MOVE_SPARK, MOVE_CONFUSION},
                 {MOVE_THUNDER_WAVE, MOVE_STUN_SPORE, MOVE_CONFUSE_RAY}, {MOVE_PROTECT, MOVE_REFLECT, MOVE_LIGHT_SCREEN}},
                {{MOVE_RETURN, MOVE_SLUDGE_BOMB, MOVE_BRICK_BREAK}, {MOVE_ICE_BEAM, MOVE_SURF, MOVE_FLAMETHROWER},
                 {MOVE_TOXIC, MOVE_THUNDER_WAVE, MOVE_SLEEP_POWDER}, {MOVE_PROTECT, MOVE_RECOVER, MOVE_SUBSTITUTE}},
            };
            for (u32 i = 0; i < MAX_MON_MOVES; i++)
                SetMonMoveSlot(mon, sketches[(level >= 20) + (level >= 40)][i][Roll(3)], i);
            return;
        }
        if (species == SPECIES_DELIBIRD)
            moves[count++] = MOVE_AURORA_BEAM;
    }
    // Oak and Hoenn trainers retain earlier level-up moves, including the
    // attacks learned before a stone evolution.
    bool32 priorStages = oak || (trainer && RunIsHoenn());
    for (u32 stage = species; stage; stage = priorStages ? PreviousStage(stage) : SPECIES_NONE)
    {
        const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(stage);
        for (u32 i = 0; count < ARRAY_COUNT(moves) && list[i].move != LEVEL_UP_MOVE_END && list[i].level <= level; i++)
            moves[count++] = list[i].move;
    }
    if (!oak && strong && level >= 66)
    {
        const u16 *tm = GetSpeciesTeachableLearnset(species);
        for (u32 i = 0; tm[i] != MOVE_UNAVAILABLE && count < ARRAY_COUNT(moves); i++)
            moves[count++] = tm[i];
    }
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        u32 best = 0;
        u16 chosen = MOVE_NONE;
        for (u32 i = 0; i < count; i++)
        {
            if (!moves[i])
                continue;
            u32 power = GetMovePower(moves[i]);
            u32 score = 1 + i * 3 + Roll(strong ? 15 : 50);
            if (slot == 0 && power)
                score += 1000;
            if (strong)
            {
                enum Type type = GetMoveType(moves[i]);
                score += min(power, 100) + GetMoveAccuracy(moves[i]) / 4;
                if (power && (GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type))
                    score += 50;
                for (u32 j = 0; j < slot; j++)
                    if (GetMoveType(GetMonData(mon, MON_DATA_MOVE1 + j)) == type)
                        score /= 3;
            }
            if (score > best)
            {
                chosen = moves[i];
                best = score;
            }
        }
        SetMonMoveSlot(mon, chosen, slot);
        for (u32 i = 0; i < count; i++)
            if (moves[i] == chosen)
                moves[i] = MOVE_NONE;
    }
}

u32 RunFavorableNature(u32 species, u32 personality)
{
    if (species >= ARRAY_COUNT(sFavorableNatures))
        species = GetBaseSpecies(species);
    if (species >= ARRAY_COUNT(sFavorableNatures))
        return NATURE_TIMID;

    const u8 *pool = sFavorableNatures[species];
    u32 count = 0;
    while (count < ARRAY_COUNT(sFavorableNatures[0]) && pool[count] != NATURE_HARDY)
        count++;

    // Use the original random personality before forcing the nature. No extra
    // encounter rolls, so replaying a wild or boss team still gives the same mon.
    return pool[((u64)personality * count) >> 32];
}

enum GenerationRole { ENEMY_MON, PLAYER_OFFER, BOSS_REPLAY };

static void GenerateWithNature(struct Pokemon *mon, u32 species, u32 level, enum GenerationRole role, bool32 strong, const struct OakPartner *oak, u32 nature)
{
    bool32 player = role == PLAYER_OFFER;
    u32 shiny = player && species == RunBeastSpecies()
        ? (RunIsHoenn() ? RUN.hoenn.roamerShiny : RUN.beastShiny) : Roll(512) == 0;
    if (!player && gRunOpponent == JB_RED_GYARADOS && species == SPECIES_GYARADOS)
        shiny = TRUE;
    u32 pid = Roll(65536) << 16;
    pid |= Roll(65536);
    bool32 baby = RunIsHoenn() ? species < ARRAY_COUNT(gHoennSpecies) && gHoennSpecies[species].isBaby
                               : RunIsJohto() && species <= SPECIES_CELEBI && gJohtoSpecies[species].isBaby;
    if (nature != NATURE_RANDOM || baby || shiny || (player && (RUN.phase == RUN_WILD || RUN.phase == RUN_WILD_RECRUIT)))
    {
        if (nature == NATURE_RANDOM)
            nature = RunFavorableNature(species, pid);
        ModifyPersonalityForNature(&pid, nature);
        // The helper can wrap at the ends of the 32-bit personality range.
        if (GetNatureFromPersonality(pid) != nature)
            pid = nature;
    }

    u32 ivs = Roll(32768) << 15;
    ivs |= Roll(32768);
    if (baby)
        for (u32 stat = 0; stat < NUM_STATS; stat++)
            ivs |= 24u << (5 * stat);
    if (shiny || (!player && (gRunOpponent == JG_TOWERS || gRunOpponent == JG_RED || RunIsHoennFinale(gRunOpponent))))
        ivs = 0x3FFFFFFF;
    if (oak)
    {
        pid = oak->personality;
        ivs = oak->ivs;
        shiny = oak->shiny;
    }
    CreateMon(mon, species, level, pid, role == ENEMY_MON ? OTID_STRUCT_PRESET(RUN.seed) : OTID_STRUCT_PLAYER_ID);
    if (oak)
        SetMonData(mon, MON_DATA_HELD_ITEM, &oak->item);
    SetMonData(mon, MON_DATA_IVS, &ivs);
    SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    bool32 regionalTrainer = RunIsJohtoTrainer(gRunOpponent) || RunIsHoennTrainer(gRunOpponent);
    if (player || oak || gRunOpponent < BROCK || regionalTrainer)
        SetRegularMoves(mon, species, level, strong, oak != NULL, !player && regionalTrainer);
    if (player)
        RunApplyBank(mon);
    else
    {
        // Match the native trainer party builder's opt-out values.
        u32 blocked = BLOCK_AI_DYNAMAX;
        SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &blocked);
        blocked = TYPE_MYSTERY;
        SetMonData(mon, MON_DATA_TERA_TYPE, &blocked);
        CalculateMonStats(mon);
        if (!oak && gRunOpponent >= BROCK && !regionalTrainer && !RunIsJohtoFinale(gRunOpponent) && !RunIsHoennFinale(gRunOpponent))
            SetBossMoves(mon, species, level, gRunOpponent);
    }
    u32 hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

static void Generate(struct Pokemon *mon, u32 species, u32 level, enum GenerationRole role, bool32 strong, const struct OakPartner *oak)
{
    GenerateWithNature(mon, species, level, role, strong, oak, NATURE_RANDOM);
}

// Trainer pools can contain Shedinja even though it never enters a recruit bag.
// Legendary and mythical encounters have their own generators.
static u32 HoennStage(u32 species, u32 level, bool32 boss)
{
    if (species >= ARRAY_COUNT(gHoennSpecies))
        return SPECIES_NONE;
    const struct HoennSpecies *entry = &gHoennSpecies[species];
    if (entry->pool != HOENN_STANDARD && entry->pool != HOENN_EVOLUTION_ONLY)
        return SPECIES_NONE;
    while (entry->previous && level < (boss ? entry->bossLevel : entry->level))
    {
        species = entry->previous;
        entry = &gHoennSpecies[species];
    }
    return species;
}

u32 RunStageAtLevel(u32 species, u32 level)
{
    if (RunIsHoenn())
        return HoennStage(species, level, FALSE);
    if (RunIsJohto())
    {
        if (species > SPECIES_CELEBI)
            return SPECIES_NONE;
        while (gJohtoSpecies[species].level > level)
            species = gJohtoSpecies[species].previous;
        return species;
    }
    if (species >= ARRAY_COUNT(sStage))
        return SPECIES_NONE;
    while (sStage[species].level > level)
        species = sStage[species].previous;
    return species;
}

u32 RunBossStageAtLevel(u32 species, u32 level)
{
    if (RunIsHoenn())
        return HoennStage(species, level, TRUE);
    if (RunIsJohto())
    {
        if (species > SPECIES_CELEBI)
            return SPECIES_NONE;
        while (gJohtoSpecies[species].bossLevel > level)
            species = gJohtoSpecies[species].previous;
        return species;
    }
    if (species >= ARRAY_COUNT(sStage))
        return SPECIES_NONE;
    while (sStage[species].previous)
    {
        const struct Stage *stage = &sStage[species];
        if (level >= (stage->bossLevel ? stage->bossLevel : stage->level))
            break;
        species = stage->previous;
    }
    return species;
}

u16 RunDuplicateItem(u16 item)
{
    if (item == ITEM_NONE)
        return ITEM_NONE;
    // Wild fights and numbered battles can share a floor, but never a roll.
    u32 battle = RUN.floor * 2 + (RUN.phase == RUN_WILD);
    sRandom = LocalRandomSeed(RUN.seed ^ (battle * 0xD1B54A35u));
    if (Roll(4) == 0 && AddBagItem(item, 1))
        return item;
    return ITEM_NONE;
}

u32 RunPickupItem(void)
{
    static const u16 items[] = {
        ITEM_SUPER_POTION, ITEM_HYPER_POTION, ITEM_FULL_HEAL, ITEM_REVIVE,
        ITEM_LUM_BERRY, ITEM_SITRUS_BERRY, ITEM_LEPPA_BERRY,
    };
    // One reproducible roll per victory, independent of enemy and reward rolls.
    sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x27D4EB2D));
    if (Roll(10) != 0)
        return ITEM_NONE;
    return items[Roll(ARRAY_COUNT(items))];
}

static void GenerateSpecial(struct Pokemon *mon, const struct RunSpecialData *data, u32 level)
{
    u32 pid = Roll(65536) << 16;
    pid |= Roll(65536);
    ModifyPersonalityForNature(&pid, data->nature);
    // Pick the branch independently, then generate a matching personality.
    if (data->species == SPECIES_WURMPLE_SURPRISE)
    {
        bool32 silcoon = UniformRoll(2);
        while (((pid >> 16) % 10 >= 5) != silcoon)
        {
            pid = Roll(65536) << 16;
            pid |= Roll(65536);
            ModifyPersonalityForNature(&pid, data->nature);
        }
    }
    if (data->species == SPECIES_AMPHAROS_AMPHY)
        while ((pid & 255) >= 127)
            pid += NUM_NATURES;
    CreateMon(mon, data->species, data->fixedLevel ? data->fixedLevel : level, pid, OTID_STRUCT_PLAYER_ID);
    u32 ivs = 0x3FFFFFFF;
    u32 shiny = data->shiny || Roll(512) == 0;
    SetMonData(mon, MON_DATA_IVS, &ivs);
    SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    SetMonData(mon, MON_DATA_NICKNAME, data->nickname);
    SetMonData(mon, MON_DATA_HELD_ITEM, &data->item);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, data->moves[i], i);
    RunApplyBank(mon);
    u32 hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

static u32 BuildTeam(u32 floor, struct Pokemon *party, bool32 replay);

static void ImproveWildIVs(struct Pokemon *mon)
{
    // Fold the original five-bit roll into 16..31, then keep the better
    // of two independent rolls. A shiny's perfect 31 can never decrease.
    for (u32 field = MON_DATA_HP_IV; field <= MON_DATA_SPDEF_IV; field++)
    {
        u32 first = GetMonData(mon, field) | 16;
        u32 second = 16 + Roll(16);
        u32 iv = max(first, second);
        SetMonData(mon, field, &iv);
    }
    CalculateMonStats(mon);
    u32 hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// The saved seed and highest scheduled slot fix the final offer from run
// start. Replay that roll on every sighting and reload without saving a mon.
static u32 BeastFinalFloor(void)
{
    u32 floor = 2;
    for (u32 slots = RoamerSlots(); slots > 1; slots >>= 1)
        floor += RUN_STAGE_SIZE;
    return floor;
}

static void GenerateBeast(struct Pokemon *mon, u32 level)
{
    u32 species = RunBeastSpecies();
    Generate(mon, species, level, PLAYER_OFFER, FALSE, NULL);
    ImproveWildIVs(mon);
    if (RunIsHoenn())
    {
        static const u16 coverage[] = {MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_SURF};
        SetMonMoveSlot(mon, MOVE_DRAGON_CLAW, 0);
        SetMonMoveSlot(mon, MOVE_PSYCHIC, 1);
        SetMonMoveSlot(mon, coverage[UniformRoll(ARRAY_COUNT(coverage))], 2);
        SetMonMoveSlot(mon, species == SPECIES_LATIOS ? MOVE_CALM_MIND : level >= 45 ? MOVE_RECOVER : MOVE_WISH, 3);
        return;
    }
    SetMonMoveSlot(mon, MOVE_BITE, 1);
    if (species == SPECIES_SUICUNE)
    {
        SetMonMoveSlot(mon, MOVE_SURF, 0);
        SetMonMoveSlot(mon, MOVE_ICE_BEAM, 2);
        SetMonMoveSlot(mon, Roll(2) ? MOVE_RAIN_DANCE : MOVE_PROTECT, 3);
    }
    else
    {
        bool32 fire = species == SPECIES_ENTEI;
        SetMonMoveSlot(mon, fire ? MOVE_FLAMETHROWER : MOVE_THUNDERBOLT, 0);
        SetMonMoveSlot(mon, Roll(2) ? MOVE_DIG : MOVE_IRON_TAIL, 2);
        SetMonMoveSlot(mon, fire ? MOVE_SUNNY_DAY : level >= 51 ? MOVE_REFLECT : MOVE_PROTECT, 3);
    }
}

static const u16 boosts[] = {
    ITEM_CHARCOAL, ITEM_MYSTIC_WATER, ITEM_MAGNET, ITEM_MIRACLE_SEED,
    ITEM_BLACK_BELT, ITEM_NEVER_MELT_ICE, ITEM_TWISTED_SPOON, ITEM_SHARP_BEAK, ITEM_SILK_SCARF,
    ITEM_HARD_STONE, ITEM_SOFT_SAND, ITEM_POISON_BARB, ITEM_SPELL_TAG, ITEM_METAL_COAT,
    ITEM_DRAGON_FANG, ITEM_SILVER_POWDER, ITEM_BLACK_GLASSES,
};

static const u16 utility[] = {
    ITEM_QUICK_CLAW, ITEM_SHELL_BELL, ITEM_FOCUS_BAND, ITEM_CHOICE_BAND,
    ITEM_SCOPE_LENS, ITEM_KINGS_ROCK, ITEM_BRIGHT_POWDER, ITEM_WHITE_HERB, ITEM_MENTAL_HERB,
    ITEM_AMULET_COIN, ITEM_EXP_SHARE, ITEM_MACHO_BRACE, ITEM_LUCKY_EGG,
};

u32 RunScavenge(void)
{
    if (!RunIsHoenn() || RUN.phase != RUN_READY || !RUN.floor || RUN.floor >= RUN_END)
        return ITEM_NONE;
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        if (GetMonAbility(&TEAM[i]) != ABILITY_SCAVENGER)
            continue;
        sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x37238AD5));
        if (UniformRoll(10) >= 3)
            return ITEM_NONE;
        u32 pick = UniformRoll(ARRAY_COUNT(boosts) + ARRAY_COUNT(utility));
        return pick < ARRAY_COUNT(boosts) ? boosts[pick] : utility[pick - ARRAY_COUNT(boosts)];
    }
    return ITEM_NONE;
}

u32 RunSantaDelivery(void)
{
    if (!RunIsJohto() || RUN.phase != RUN_READY || !RUN.floor || RUN.floor > RUN_END
        || (RUN.floor < RUN_GAUNTLET && RUN.floor % RUN_STAGE_SIZE))
        return ITEM_NONE;
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        if (GetMonData(&TEAM[i], MON_DATA_SPECIES) != SPECIES_DELIBIRD_SANTA)
            continue;
        sRandom = LocalRandomSeed(RUN.seed ^ (RUN.floor * 0x724D83AB));
        u32 gift = Roll(100);
        if (gift < 25) return ITEM_HYPER_POTION;
        if (gift < 45) return ITEM_FULL_HEAL;
        if (gift < 60) return ITEM_RARE_CANDY;
        if (gift < 70) return ITEM_FULL_RESTORE;
        if (gift < 80) return boosts[Roll(ARRAY_COUNT(boosts))];
        if (gift < 95) return ITEM_REVIVE;
        return ITEM_MAX_REVIVE;
    }
    return ITEM_NONE;
}

void RunGenerateOffers(void)
{
    static const u16 berries[] = {
        ITEM_LUM_BERRY, ITEM_SITRUS_BERRY, ITEM_CHESTO_BERRY, ITEM_PERSIM_BERRY,
        ITEM_LIECHI_BERRY, ITEM_GANLON_BERRY, ITEM_SALAC_BERRY, ITEM_PETAYA_BERRY,
        ITEM_APICOT_BERRY, ITEM_LANSAT_BERRY, ITEM_STARF_BERRY,
    };
    u16 choices[SPECIES_CELEBI];
    u32 focused = 0;
    bool32 beast = RunBeastAppearance() != 0;
    u32 floor = beast ? BeastFinalFloor() : RUN.floor;
    u32 count = 0, level = RunLevel(floor);
    sRandom = LocalRandomSeed(RUN.seed ^ (floor * 0x9E3779B9) ^ (RUN.draft * 0x51ED270B));
    if (beast)
    {
        GenerateBeast(&gRunOffers[0], level);
        return;
    }
    u32 special = RunCurrentSpecial();
    if (special)
    {
        GenerateSpecial(&gRunOffers[0], &gRunSpecials[special], level + gRunSpecials[special].extraLevels);
        if (special == SPECIAL_OMELETTE)
        {
            u8 egg = TRUE, cycles = 255;
            u16 item = ITEM_NONE;
            SetMonData(&gRunOffers[0], MON_DATA_IS_EGG, &egg);
            SetMonData(&gRunOffers[0], MON_DATA_FRIENDSHIP, &cycles);
            SetMonData(&gRunOffers[0], MON_DATA_HELD_ITEM, &item);
        }
        if (special == SPECIAL_CLONES)
            for (u32 i = 0; i < ARRAY_COUNT(sOtherClones); i++)
                GenerateSpecial(&gRunOffers[i + 1], &sOtherClones[i], level);
        return;
    }
    if (RUN.phase == RUN_RECRUIT && RUN.floor > 1 && (RUN.floor - 1) % RUN_STAGE_SIZE == 0)
    {
        // Battle cleanup clears the enemy party. Replay the original seed and
        // battle floor, including any TM rolls, without touching the live party.
        struct Pokemon original[PARTY_SIZE];
        BuildTeam(RUN.floor - 1, original, TRUE);
        return;
    }
    if (RunIsHoenn())
    {
        for (u32 s = 1; s < ARRAY_COUNT(gHoennSpecies); s++)
            if (RunHoennCanRecruit(s, level))
                choices[count++] = s;
    }
    else if (RunIsJohto())
    {
        // Keep focused candidates in the prefix of the full species bag.
        for (u32 pool = JOHTO_BOTH; pool >= JOHTO_FULL_ONLY; pool--)
        {
            for (u32 s = 1; s <= SPECIES_CELEBI; s++)
                if (gJohtoSpecies[s].pool == pool && gJohtoSpecies[s].level <= level)
                    choices[count++] = s;
            if (pool == JOHTO_BOTH)
                focused = count;
        }
    }
    else
    {
        for (u32 s = 1; s <= SPECIES_MEW; s++)
            if (RunStageAtLevel(s, level) == s && (s < SPECIES_ARTICUNO || (s >= SPECIES_DRATINI && s <= SPECIES_DRAGONITE)))
                choices[count++] = s;
    }
    // Keep three rolls so recruitment and the bonus Berry stay reproducible.
    u32 boost = Roll(ARRAY_COUNT(boosts));
    u32 other = Roll(ARRAY_COUNT(utility));
    gRunItems[0] = boosts[boost];
    gRunItems[1] = utility[other];

    // Draw from both pools, skipping the already offered item in each.
    u32 remainingBoosts = ARRAY_COUNT(boosts) - 1;
    u32 wildcard = Roll(remainingBoosts + ARRAY_COUNT(utility) - 1);
    if (wildcard < remainingBoosts)
        gRunItems[2] = boosts[wildcard + (wildcard >= boost)];
    else
    {
        wildcard -= remainingBoosts;
        gRunItems[2] = utility[wildcard + (wildcard >= other)];
    }
    bool32 allowMythical = TRUE;
    bool32 wild = RUN.phase == RUN_WILD || RUN.phase == RUN_WILD_RECRUIT;
    for (u32 i = 0; i < (wild ? 1 : ARRAY_COUNT(gRunOffers)); i++)
    {
        u32 j = Roll(count + allowMythical);
        u32 species = RunIsHoenn() ? SPECIES_JIRACHI : RunIsJohto() ? SPECIES_CELEBI : SPECIES_MEW;
        if (j == count && Roll(2) == 0)
            j = Roll(count);
        if (j == count)
            allowMythical = FALSE;
        else
        {
            // The first roll already supplies a uniform full-pool index.
            if (focused && Roll(2))
                j = UniformRoll(focused);
            species = choices[j];
            if (j < focused)
            {
                choices[j] = choices[--focused];
                j = focused;
            }
            choices[j] = choices[--count];
        }
        Generate(&gRunOffers[i], species, level, PLAYER_OFFER, FALSE, NULL);
    }
    if (wild)
    {
        ImproveWildIVs(&gRunOffers[0]);
        return;
    }
    gRunBerry = berries[Roll(ARRAY_COUNT(berries))];
}

u32 RunSpeciesPower(u32 species, u32 level)
{
    static const u8 levels[] = {5, 20, 35, 70};
    const u8 *power;
    if (RunIsHoenn())
    {
        species = RunHoennBaseSpecies(species);
        if (!species)
            return 0;
        power = species <= SPECIES_CELEBI ? gJohtoSpecies[species].power : gHoennSpecies[species].power;
    }
    else
    {
        if (species > (RunIsJohto() ? SPECIES_CELEBI : SPECIES_MEW))
            return 0;
        power = RunIsJohto() ? gJohtoSpecies[species].power : sPower[species];
    }
    if (level <= levels[0])
        return power[0];
    for (u32 i = 1; i < ARRAY_COUNT(levels); i++)
    {
        if (level <= levels[i])
        {
            u32 span = levels[i] - levels[i - 1];
            u32 offset = level - levels[i - 1];
            return (power[i - 1] * (span - offset) + power[i] * offset + span / 2) / span;
        }
    }
    return power[ARRAY_COUNT(levels) - 1];
}

static bool32 SharesFamilySlot(u32 id, u32 species)
{
    if (id == BLACK_BELT)
        return species == SPECIES_HITMONLEE || species == SPECIES_HITMONCHAN;
    if (id == COOLTRAINER)
        return species == SPECIES_VAPOREON || species == SPECIES_JOLTEON || species == SPECIES_FLAREON;
    return FALSE;
}

// Build a weighted candidate order before resolving levels or evolutions.
// Common lines may recur at reduced odds. A rare addition gets one chance.
static u32 OrderFamilies(u16 *pool, u32 size, u32 id)
{
    if (id > KOICHI)
        return size; // Snorlax, the ghost and the finale have scripted pools.

    u16 families[ARRAY_COUNT(gRunOpponents[0].pool)];
    u8 weights[ARRAY_COUNT(families)];
    u8 uses[ARRAY_COUNT(families)] = {};
    memcpy(families, pool, sizeof(families));
    memcpy(weights, sFamilyWeights[id], sizeof(weights));
    u32 count = id == KOICHI ? 2 : (id >= BROCK);
    for (u32 i = 0; i < count; i++)
        uses[i]++;

    while (count < ARRAY_COUNT(families))
    {
        u32 total = 0;
        for (u32 i = 0; i < size; i++)
            total += weights[i];
        if (total == 0)
            break;

        u32 roll = Roll(total);
        u32 pick = 0;
        while (roll >= weights[pick])
            roll -= weights[pick++];
        pool[count++] = families[pick];
        uses[pick]++;
        u32 weight = sFamilyWeights[id][pick];
        u32 maxUses = weight >= 30 ? 3 : weight >= 12 ? 2 : 1;
        weights[pick] = uses[pick] >= maxUses ? 0 : weight / (1 + uses[pick]);

        // Black Belts share one Hitmon slot. The Cooltrainer's Eevee
        // branches likewise represent a single family.
        if (SharesFamilySlot(id, families[pick]))
        {
            for (u32 i = 0; i < size; i++)
                if (SharesFamilySlot(id, families[i]))
                    weights[i] = 0;
        }
    }
    return count;
}

struct EnemyPick
{
    u16 species;
    u8 level;
};

// Reconstruct the shuffle from the run seed without consuming party rolls.
u32 RunJohtoTrainerAt(u32 seed, u32 floor)
{
    if (!floor || floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0)
        return JT_COUNT;
    u32 index = floor - 1 - floor / RUN_STAGE_SIZE;
    u8 bag[JT_COUNT];
    for (u32 i = 0; i < JT_COUNT; i++)
        bag[i] = i;
    rng_value_t saved = sRandom;
    sRandom = LocalRandomSeed(seed ^ 0xAB328791);
    u32 pick = 0;
    for (u32 i = 0; i <= index; i++)
    {
        u32 j = i + UniformRoll(JT_COUNT - i);
        pick = bag[j];
        bag[j] = bag[i];
    }
    sRandom = saved;
    return pick;
}

// Replay only the draws from this format's bag. The team and identity
// rolls stay independent of how many earlier battles have been played.
u32 RunHoennTrainerAt(u32 floor)
{
    if (!RunIsHoenn() || !floor || floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0)
        return HT_COUNT;
    bool32 pair = RunHoennDoubleAt(floor);
    u32 size = pair ? HOENN_PAIRS : HOENN_SINGLES;
    u8 bag[HOENN_SINGLES];
    for (u32 i = 0; i < size; i++)
        bag[i] = (pair ? HOENN_SINGLES : 0) + i;
    rng_value_t saved = sRandom;
    sRandom = LocalRandomSeed(RUN.seed ^ (pair ? 0x04D7AD25 : 0x379B2ACD));
    u32 pick = HT_COUNT;
    for (u32 i = 1; i <= floor; i++)
    {
        if (i % RUN_STAGE_SIZE == 0 || RunHoennDoubleAt(i) != pair)
            continue;
        u32 j = UniformRoll(size);
        pick = bag[j];
        bag[j] = bag[--size];
    }
    sRandom = saved;
    return pick;
}

// Shuffle whole pairs or individual families without replacement. The first
// two opponents in a double always belong to the same pair.
static u32 OrderHoennFamilies(u16 *order, u32 id, u32 floor)
{
    const struct HoennTrainer *profile = &gHoennTrainers[id];
    u32 step = id >= HOENN_SINGLES ? 2 : 1;
    u8 weights[ARRAY_COUNT(profile->families)] = {};
    u32 total = 0, count = 0;
    for (u32 i = 0; i < ARRAY_COUNT(weights); i += step)
    {
        if (profile->families[i].species == SPECIES_SHEDINJA && (floor < 7 || RunLevel(floor) < 20))
            continue;
        weights[i] = profile->families[i].weight;
        total += weights[i];
    }
    while (total)
    {
        u32 roll = UniformRoll(total);
        for (u32 i = 0; i < ARRAY_COUNT(weights); i += step)
        {
            if (roll < weights[i])
            {
                for (u32 j = 0; j < step; j++)
                    order[count++] = profile->families[i + j].species;
                total -= weights[i];
                weights[i] = 0;
                break;
            }
            roll -= weights[i];
        }
    }
    return count;
}

static u32 OrderJohtoFamilies(u16 *order, u32 id)
{
    const struct JohtoFamily *families = gJohtoTrainers[id].families;
    u8 weights[ARRAY_COUNT(gJohtoTrainers[0].families)];
    u8 uses[ARRAY_COUNT(weights)] = {};
    u32 total = 0, focused = 0, count = 0;
    for (u32 i = 0; i < ARRAY_COUNT(weights); i++)
    {
        weights[i] = families[i].weight;
        total += weights[i];
        if (families[i].focused)
            focused += weights[i];
    }
    while (total)
    {
        u32 pick;
        if (id == JT_TWINS && count == 1)
            pick = order[0] ^ 1; // Adjacent entries are complementary partners.
        else
        {
            bool32 narrow = focused && Roll(2);
            u32 roll = UniformRoll(narrow ? focused : total);
            for (pick = 0; pick < ARRAY_COUNT(weights); pick++)
            {
                if (narrow && !families[pick].focused)
                    continue;
                if (roll < weights[pick])
                    break;
                roll -= weights[pick];
            }
        }
        order[count++] = pick;
        u32 weight = families[pick].weight;
        u32 limit = weight >= 30 ? 3 : weight >= 12 ? 2 : 1;
        if (families[pick].forms[0] == SPECIES_HITMONLEE || families[pick].forms[0] == SPECIES_VAPOREON)
            limit = 1;
        u32 next = ++uses[pick] >= limit ? 0 : weight / (1 + uses[pick]);
        total -= weights[pick] - next;
        if (families[pick].focused)
            focused -= weights[pick] - next;
        weights[pick] = next;
    }
    return count;
}

static u32 JohtoTrainerStage(u32 id, u32 index, u32 level)
{
    const struct JohtoFamily *family = &gJohtoTrainers[id].families[index];
    u8 options[ARRAY_COUNT(family->forms)];
    u32 n = 0;
    for (u32 i = 0; i < ARRAY_COUNT(options) && family->forms[i]; i++)
        if (gJohtoSpecies[family->forms[i]].level <= level)
            options[n++] = family->forms[i];
    return n ? options[UniformRoll(n)] : RunStageAtLevel(family->forms[0], level);
}

static bool32 HasTrainerAttack(u32 species, u32 level)
{
    if (species == SPECIES_SMEARGLE || species == SPECIES_DELIBIRD || species == SPECIES_DITTO
        || species == SPECIES_WOBBUFFET || species == SPECIES_UNOWN)
        return TRUE;
    for (u32 s = species; s; s = RunIsHoenn() ? PreviousStage(s) : SPECIES_NONE)
    {
        const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(s);
        for (u32 i = 0; list[i].move != LEVEL_UP_MOVE_END && list[i].level <= level; i++)
            if (GetMovePower(list[i].move))
                return TRUE;
    }
    return FALSE;
}

u8 RunJohtoBossClass(u32 id)
{
    if (RunIsJohtoFinale(id))
    {
        static const u8 classes[] = {TRAINER_CLASS_PKMN_PROF_FRLG, TRAINER_CLASS_RIVAL_LATE_FRLG,
            TRAINER_CLASS_CHAMPION_FRLG, TRAINER_CLASS_LEADER_FRLG, TRAINER_CLASS_BOSS_FRLG, TRAINER_CLASS_PKMN_TRAINER_1};
        return classes[id - JG_OAK];
    }
    return sJohtoBossRules[id - JB_FIRST].trainerClass;
}

u8 RunJohtoBossEnvironment(u32 id)
{
    if (RunIsJohtoFinale(id))
    {
        static const u8 environments[] = {BATTLE_ENVIRONMENT_BUILDING, BATTLE_ENVIRONMENT_MOUNTAIN,
            BATTLE_ENVIRONMENT_CHAMPION, BATTLE_ENVIRONMENT_GYM, BATTLE_ENVIRONMENT_RAYQUAZA, BATTLE_ENVIRONMENT_MOUNTAIN};
        return environments[id - JG_OAK];
    }
    return sJohtoBossRules[id - JB_FIRST].environment;
}

// Resolve once at battle setup so scenery and environment-dependent moves
// use the same stage boss, including wild encounters and roaming beasts.
u8 RunBattleEnvironment(void)
{
    static const u8 kanto[] = {
        [BROCK] = BATTLE_ENVIRONMENT_MOUNTAIN,
        [MISTY] = BATTLE_ENVIRONMENT_POND,
        [SURGE] = BATTLE_ENVIRONMENT_GYM,
        [ERIKA] = BATTLE_ENVIRONMENT_LONG_GRASS,
        [KOGA] = BATTLE_ENVIRONMENT_SIDNEY,
        [SABRINA] = BATTLE_ENVIRONMENT_PHOEBE,
        [BLAINE] = BATTLE_ENVIRONMENT_MAGMA,
        [VIRIDIAN] = BATTLE_ENVIRONMENT_SAND,
        [HIDEOUT] = BATTLE_ENVIRONMENT_MAGMA,
        [SILPH] = BATTLE_ENVIRONMENT_BUILDING,
        [ANNE] = BATTLE_ENVIRONMENT_WATER,
        [BLUE_SILPH] = BATTLE_ENVIRONMENT_BUILDING,
        [LORELEI] = BATTLE_ENVIRONMENT_GLACIA,
        [BRUNO] = BATTLE_ENVIRONMENT_MOUNTAIN,
        [AGATHA] = BATTLE_ENVIRONMENT_PHOEBE,
        [LANCE] = BATTLE_ENVIRONMENT_DRAKE,
        [KOICHI] = BATTLE_ENVIRONMENT_GYM,
        [SLEEPER] = BATTLE_ENVIRONMENT_GRASS,
        [GHOST_BOSS] = BATTLE_ENVIRONMENT_PHOEBE,
        [PROF_OAK] = BATTLE_ENVIRONMENT_GRASS,
        [ACE_M] = BATTLE_ENVIRONMENT_SAND,
        [ACE_F] = BATTLE_ENVIRONMENT_LONG_GRASS,
        [BIRDS] = BATTLE_ENVIRONMENT_CAVE,
        [CHAMPION] = BATTLE_ENVIRONMENT_CHAMPION,
        [FINAL_BOSS] = BATTLE_ENVIRONMENT_CAVE,
    };

    if (!HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) || !RunCanContinue()
        || (RUN.phase != RUN_READY && RUN.phase != RUN_WILD))
        return BATTLE_ENVIRONMENT_COUNT;

    u32 boss = RunBoss(RUN.floor);
    if (RunIsHoennFinale(boss))
        return sHoennFinale[boss - HG_BRANDON].environment;
    if (RunIsHoennBoss(boss))
        return sHoennBossRules[boss - HB_FIRST].environment;
    if (RunIsJohtoBoss(boss) || RunIsJohtoFinale(boss))
        return RunJohtoBossEnvironment(boss);
    if (boss >= BROCK && boss < ARRAY_COUNT(kanto))
        return kanto[boss];
    return BATTLE_ENVIRONMENT_COUNT;
}

// The rival's choice must survive retries and agree with his gauntlet team.
u32 RunSilverStarter(u32 seed)
{
    static const u8 starters[] = {SPECIES_MEGANIUM, SPECIES_TYPHLOSION, SPECIES_FERALIGATR};
    rng_value_t saved = sRandom;
    sRandom = LocalRandomSeed(seed ^ 0x68A2ED39);
    u32 starter = starters[UniformRoll(ARRAY_COUNT(starters))];
    sRandom = saved;
    return starter;
}

static u32 JohtoBossStage(u32 id, u32 target, u32 level)
{
    if (id == JB_KIMONO_GIRLS || (id == JB_RED_GYARADOS && target == SPECIES_GYARADOS))
        return target;
    return RunBossStageAtLevel(target, level);
}

// Distinct evolved branches count as different partners. At low levels the
// three Hitmons collapse to a single Tyrogue, for example.
static u32 BossPartnerKey(u32 id, u32 species)
{
    if (!RunIsJohtoBoss(id))
        return RunStageAtLevel(species, 1);
    // Split evolutions with different roles are separate recruitment options.
    if (id == JB_KIMONO_GIRLS || id == JB_RED_GYARADOS || species == SPECIES_HITMONLEE
        || species == SPECIES_HITMONCHAN || species == SPECIES_HITMONTOP || species == SPECIES_BELLOSSOM)
        return species;
    return RunStageAtLevel(species, 1);
}

u8 RunHoennBossClass(u32 id)
{
    if (RunIsHoennFinale(id))
        return sHoennFinale[id - HG_BRANDON].trainerClass;
    return sHoennBossRules[id - HB_FIRST].trainerClass;
}

// Use the battle floor even on replay, when the saved floor has advanced.
static u32 OrderHoennBoss(u16 *pool, const u16 *roster, u32 size, u32 floor, u32 id)
{
    if (id == HB_KECLEON)
    {
        for (u32 i = 0; i < PARTY_SIZE; i++)
            pool[i] = SPECIES_KECLEON;
        return PARTY_SIZE;
    }
    const struct HoennBossRules *rules = &sHoennBossRules[id - HB_FIRST];
    u32 count = RunHoennScheduledDouble(floor) ? 2 : 1;
    // The first two slots are always eligible for recruitment. Shedinja
    // can only fill a later slot, and only from stage three at level 20+.
    u32 used = 0;
    while (count < size)
    {
        u8 weights[ARRAY_COUNT(rules->weights)] = {};
        u32 total = 0;
        for (u32 i = 0; i < size; i++)
        {
            if (used & (1u << i))
                continue;
            if (roster[i] == SPECIES_SHEDINJA && (floor < 3 * RUN_STAGE_SIZE || RunLevel(floor) < 20 || count < 2))
                continue;
            weights[i] = rules->weights[i];
            total += weights[i];
        }
        if (!total)
            break;
        u32 roll = UniformRoll(total);
        for (u32 i = 0; i < size; i++)
        {
            if (roll < weights[i])
            {
                pool[count++] = roster[i];
                used |= 1u << i;
                break;
            }
            roll -= weights[i];
        }
    }
    return count;
}

static u32 OrderJohtoBoss(u16 *pool, const u16 *roster, u32 size, u32 level, u32 id)
{
    const struct JohtoBossRules *rules = &sJohtoBossRules[id - JB_FIRST];
    u8 uses[SPECIES_CELEBI + 1] = {};
    u8 weights[ARRAY_COUNT(rules->weights)];
    u32 ace = id == JB_KIMONO_GIRLS ? UniformRoll(size) : 0;
    pool[0] = roster[ace];
    uses[BossPartnerKey(id, JohtoBossStage(id, pool[0], level + 2))]++;
    u32 count = 1;
    while (count < ARRAY_COUNT(gRunOpponents[0].pool))
    {
        u32 full = 0, focused = 0;
        for (u32 i = 0; i < size; i++)
        {
            u32 key = BossPartnerKey(id, JohtoBossStage(id, roster[i], level));
            u32 limit = key == rules->repeat ? rules->limit : 1;
            u32 weight = rules->weights[i];
            weights[i] = !weight || uses[key] >= limit ? 0 : max(1, weight / (1 + uses[key]));
            full += weights[i];
            if (gJohtoSpecies[roster[i]].pool == JOHTO_BOTH)
                focused += weights[i];
        }
        if (!full)
            break;
        bool32 narrow = focused && Roll(2);
        u32 roll = UniformRoll(narrow ? focused : full);
        for (u32 i = 0; i < size; i++)
        {
            if (narrow && gJohtoSpecies[roster[i]].pool != JOHTO_BOTH)
                continue;
            if (roll < weights[i])
            {
                pool[count++] = roster[i];
                uses[BossPartnerKey(id, JohtoBossStage(id, roster[i], level))]++;
                break;
            }
            roll -= weights[i];
        }
    }
    return count;
}

static u32 PlanEnemyTeam(struct EnemyPick *team, const u16 *pool, u32 size, u32 level, bool32 boss, u32 floor)
{
    // Grow from roughly two ordinary opponents to five. Bosses get an extra slot's worth.
    u32 budget = 180 + 4 * (level - 5) + Roll(21) + (boss ? 90 : 0);
    if (level > 20)
        budget += 2 * (level - 20);
    u32 limit = min(PARTY_SIZE, 3 + boss + (level >= 20) + (level >= 35) + (level >= 50));
    // The opponent roster must replay identically even if the player had
    // only one usable partner. Reserve both leads before applying the cap.
    u32 minimum = RunIsHoennBoss(gRunOpponent) || RunHoennScheduledDouble(floor) ? 2 : 1;
    u32 count = 0, spent = 0;

    bool32 johto = RunIsJohtoTrainer(gRunOpponent);
    bool32 hoenn = RunIsHoennTrainer(gRunOpponent);
    u32 trainer = gRunOpponent - JOHTO_TRAINER_BASE;
    bool32 needsAttack = FALSE;
    // Always keep the shuffled lead or signature ace. Try cheaper alternatives when
    // a support would overspend. Only cycle narrow pools after using every entry.
    for (u32 i = 0; count < limit && (count < minimum || needsAttack || spent * 10 < budget * 9); i++)
    {
        if (((johto || hoenn || RunIsJohtoBoss(gRunOpponent) || RunIsHoennBoss(gRunOpponent)) && i >= size) || (i % size == 0 && count < i))
            break;
        u32 lvl = level;
        if (boss)
            lvl += count == 0 ? 2 : Roll(2);
        else if (count != 0)
        {
            lvl -= Roll(3);
            lvl = max(5, lvl);
        }
        u32 species = johto ? JohtoTrainerStage(trainer, pool[i], lvl)
                           : RunIsJohtoBoss(gRunOpponent) ? JohtoBossStage(gRunOpponent, pool[i], lvl)
                           : boss ? RunBossStageAtLevel(pool[i % size], lvl) : RunStageAtLevel(pool[i % size], lvl);
        if (!boss && count != 0 && PreviousStage(species) && Roll(5) == 0)
            species = PreviousStage(species);

        // Account for actual level differences separately from the form's rating.
        u32 cost = RunSpeciesPower(species, lvl) * (100 + 5 * lvl - 5 * level) / 100;
        // Do not break up a scheduled duo to find an attacker. If both
        // leads only know support moves, reserve a slot on the bench.
        bool32 stillNeedsAttack = (johto || hoenn) && (!count || needsAttack) && !HasTrainerAttack(species, lvl);
        if (needsAttack && count >= minimum && stillNeedsAttack)
            continue;
        if (!needsAttack && count >= minimum && spent + cost > budget + budget / 12)
            continue;
        needsAttack = stillNeedsAttack;
        team[count++] = (struct EnemyPick){species, lvl};
        spent += cost;
    }
    return count;
}

// Keep the two battle partners intact, including pre-battle items and PP.
// Only shared training is applied when transferring them to the player.
static void BossOffers(u32 id, struct Pokemon *party, u32 count, const u16 *pool, u32 size)
{
    u32 level = RunLevel(RUN.floor);
    u32 ace = GetMonData(&party[0], MON_DATA_SPECIES);
    u32 family = BossPartnerKey(id, ace);
    u8 candidates[PARTY_SIZE];
    u32 n = 0;
    for (u32 i = 1; i < count; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species != SPECIES_SHEDINJA && BossPartnerKey(id, species) != family)
            candidates[n++] = i;
    }
    u32 partner = n ? candidates[UniformRoll(n)] : 1 + UniformRoll(count - 1);
    gRunOffers[0] = party[0];
    gRunOffers[1] = party[partner];
    for (u32 i = 0; i < 2; i++)
    {
        RunApplyBank(&gRunOffers[i]);
        u32 hp = GetMonData(&gRunOffers[i], MON_DATA_MAX_HP);
        SetMonData(&gRunOffers[i], MON_DATA_HP, &hp);
    }

    u32 other = GetMonData(&party[partner], MON_DATA_SPECIES);
    u32 third;
    if (id == HB_KECLEON)
        third = SPECIES_KECLEON;
    else if (id == JB_SUDOWOODO)
        third = SPECIES_SUDOWOODO;
    else if (id == JB_RED_GYARADOS)
        third = SPECIES_MAGIKARP;
    else if (id == SLEEPER)
        third = SPECIES_SNORLAX;
    else if (id == GHOST_BOSS)
    {
        u32 best = RunStageAtLevel(SPECIES_GENGAR, level);
        third = other == best && best != SPECIES_GASTLY
            ? SPECIES_GASTLY + UniformRoll(best - SPECIES_GASTLY) : best;
    }
    else
    {
        u16 choices[ARRAY_COUNT(gRunOpponents[0].pool)];
        n = 0;
        for (u32 i = 0; i < size; i++)
        {
            if (pool[i] == SPECIES_SHEDINJA)
                continue;
            u32 target = id == JB_KIMONO_GIRLS ? pool[i] : RunStageAtLevel(pool[i], level);
            u32 base = BossPartnerKey(id, target);
            if (base != family && base != BossPartnerKey(id, other))
                choices[n++] = target;
        }
        third = choices[UniformRoll(n)];
    }
    Generate(&gRunOffers[2], third, level, PLAYER_OFFER, FALSE, NULL);
    if (id == SLEEPER || id == JB_SUDOWOODO)
    {
        u16 item = id == SLEEPER ? ITEM_LEFTOVERS : ITEM_HARD_STONE;
        SetMonData(&gRunOffers[2], MON_DATA_HELD_ITEM, &item);
    }
}

void RunGenerateWild(void)
{
    RunGenerateOffers();
    ZeroEnemyPartyMons();
    const struct RunSpecialData *data = &gRunSpecials[RunCurrentSpecial()];
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 count = 0, level = RunLevel(RUN.floor);
    gRunOpponent = BUG_CATCHER; // Supporting partners use ordinary level-up moves.
    gRunTrainer = TRAINER_NONE;
    while (count < ARRAY_COUNT(data->support) && data->support[count])
    {
        Generate(&party[count], data->support[count], level, ENEMY_MON, FALSE, NULL);
        count++;
    }
    // Goldie is the fourth Magikarp. The salesman saves Gyarados for last.
    struct Pokemon *mon = &party[count];
    if (RunCurrentSpecial() == SPECIAL_GOLDIE)
    {
        party[count] = party[count - 1];
        for (u32 i = 0; i < MAX_MON_MOVES; i++)
            SetMonMoveSlot(&party[count], i == 0 ? MOVE_TACKLE : MOVE_NONE, i);
        mon--;
    }
    u32 featured = RunCurrentSpecial() == SPECIAL_CLONES ? ARRAY_COUNT(gRunOffers) : 1;
    for (u32 i = 0; i < featured; i++)
    {
        mon[i] = gRunOffers[i];
        u32 blocked = BLOCK_AI_DYNAMAX;
        SetMonData(&mon[i], MON_DATA_DYNAMAX_LEVEL, &blocked);
        blocked = TYPE_MYSTERY;
        SetMonData(&mon[i], MON_DATA_TERA_TYPE, &blocked);
    }
    gPartiesCount[B_TRAINER_OPPONENT_A] = count + featured;
}

static const struct
{
    u8 species, portrait;
    const u8 *name;
} sKantoLeaders[] = {
    {SPECIES_ONIX, TRAINER_PIC_JOHTO_LEADER_BROCK, COMPOUND_STRING("Brock")},
    {SPECIES_STARMIE, TRAINER_PIC_JOHTO_LEADER_MISTY, COMPOUND_STRING("Misty")},
    {SPECIES_RAICHU, TRAINER_PIC_JOHTO_LEADER_SURGE, COMPOUND_STRING("Lt. Surge")},
    {SPECIES_BELLOSSOM, TRAINER_PIC_JOHTO_LEADER_ERIKA, COMPOUND_STRING("Erika")},
    {SPECIES_VENOMOTH, TRAINER_PIC_JOHTO_LEADER_JANINE, COMPOUND_STRING("Janine")},
    {SPECIES_ALAKAZAM, TRAINER_PIC_JOHTO_LEADER_SABRINA, COMPOUND_STRING("Sabrina")},
    {SPECIES_MAGMAR, TRAINER_PIC_JOHTO_LEADER_BLAINE, COMPOUND_STRING("Blaine")},
    {SPECIES_PIDGEOT, TRAINER_PIC_JOHTO_LEADER_BLUE, COMPOUND_STRING("Blue")},
};

// Match a Winstrate to their partner even when the partner is unevolved.
static const struct
{
    u16 family;
    u8 portrait;
    const u8 *name;
} sWinstrates[] = {
    {SPECIES_TAILLOW, TRAINER_PIC_COOLTRAINER_M, COMPOUND_STRING("Vito")},
    {SPECIES_ZIGZAGOON, TRAINER_PIC_POKEFAN_M, COMPOUND_STRING("Victor")},
    {SPECIES_ROSELIA, TRAINER_PIC_POKEFAN_F, COMPOUND_STRING("Victoria")},
    {SPECIES_AZURILL, TRAINER_PIC_LASS, COMPOUND_STRING("Vivi")},
    {SPECIES_MEDITITE, TRAINER_PIC_EXPERT_F, COMPOUND_STRING("Vicky")},
};

static u32 WinstrateIndex(u32 species)
{
    u32 family = RunStageAtLevel(species, 1);
    for (u32 i = 0; i < ARRAY_COUNT(sWinstrates); i++)
        if (sWinstrates[i].family == family)
            return i;
    return 0;
}

u8 RunWinstratePortrait(u32 species)
{
    return sWinstrates[WinstrateIndex(species)].portrait;
}

const u8 *RunWinstrateName(u32 species)
{
    return sWinstrates[WinstrateIndex(species)].name;
}

u8 RunLeaderPortrait(u32 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sKantoLeaders); i++)
        if (sKantoLeaders[i].species == species)
            return sKantoLeaders[i].portrait;
    return gRunOpponents[JG_LEADERS].trainer;
}

const u8 *RunLeaderName(u32 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sKantoLeaders); i++)
        if (sKantoLeaders[i].species == species)
            return sKantoLeaders[i].name;
    return COMPOUND_STRING("Kanto");
}

// The preview cycles the whole bag. Only the first six enter battle.
u32 RunJohtoLeaderAt(u32 seed, u32 slot)
{
    u8 bag[ARRAY_COUNT(sKantoLeaders)];
    for (u32 i = 0; i < ARRAY_COUNT(bag); i++)
        bag[i] = sKantoLeaders[i].species;
    rng_value_t saved = sRandom;
    sRandom = LocalRandomSeed(seed ^ 0x7824DF61);
    slot %= ARRAY_COUNT(bag);
    for (u32 i = 0; i <= slot; i++)
    {
        u32 j = i + UniformRoll(ARRAY_COUNT(bag) - i);
        u8 tmp = bag[j];
        bag[j] = bag[i];
        bag[i] = tmp;
    }
    sRandom = saved;
    return bag[slot];
}

static u32 SilverPartner(u32 usual, u32 uncommon, u32 rare)
{
    u32 roll = UniformRoll(100);
    return roll < 75 ? usual : roll < 90 ? uncommon : rare;
}

static u32 BuildHoennFinale(struct Pokemon *party, u32 id)
{
    const struct HoennFinale *fight = &sHoennFinale[id - HG_BRANDON];
    const struct HoennFinalist *team = fight->team;
    // Both have base 90 Speed, equal IVs and no EVs. Quiet Kyogre or
    // Brave Groudon activates last. Leave Drizzle, Drought and AI intact.
    if (id == HG_WEATHER && UniformRoll(2))
        team = sHoennSun;
    u32 lead = id == HG_BRANDON ? UniformRoll(fight->count) : 0;
    for (u32 i = 0; i < fight->count; i++)
    {
        const struct HoennFinalist *set = &team[(lead + i) % fight->count];
        struct Pokemon *mon = &party[i];
        GenerateWithNature(mon, set->species, fight->level, ENEMY_MON, TRUE, NULL, set->nature);
        SetMonData(mon, MON_DATA_HELD_ITEM, &set->item);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            const u16 *moves = set->moves[slot];
            u32 move = moves[moves[1] ? UniformRoll(2) : 0];
            if (move == MOVE_SOLAR_BEAM && UniformRoll(4) == 0)
                move = MOVE_PROTECT;
            SetMonMoveSlot(mon, move, slot);
        }
    }
    return fight->count;
}

static u32 BuildJohtoFinale(struct Pokemon *party, u32 id, u32 level)
{
    u8 team[PARTY_SIZE] = {};
    static const u8 redLevels[] = {80, 72, 72, 74, 74, 74};
    u32 count = PARTY_SIZE;
    switch (id)
    {
    case JG_SILVER:
        team[0] = SPECIES_CROBAT;
        team[1] = SPECIES_SNEASEL;
        team[2] = SPECIES_GENGAR;
        team[3] = RunSilverStarter(RUN.seed);
        team[4] = SilverPartner(SPECIES_MAGNETON, SPECIES_ELECTABUZZ, SPECIES_AMPHAROS);
        team[5] = SilverPartner(SPECIES_ALAKAZAM, SPECIES_HYPNO, SPECIES_ESPEON);
        break;
    case JG_LANCE:
    {
        team[0] = SPECIES_GYARADOS;
        team[1] = SPECIES_AERODACTYL;
        team[2] = team[3] = SPECIES_DRAGONITE;
        team[4] = UniformRoll(5) ? SPECIES_CHARIZARD : SPECIES_KINGDRA;
        // Allocate the entire 25% Kingdra share to the 80% Charizard path.
        if (team[4] == SPECIES_CHARIZARD && UniformRoll(16) < 5)
            team[5] = SPECIES_KINGDRA;
        else
            team[5] = UniformRoll(5) ? SPECIES_DRAGONITE : SPECIES_TYRANITAR;
        break;
    }
    case JG_LEADERS:
        for (u32 i = 0; i < count; i++)
            team[i] = RunJohtoLeaderAt(RUN.seed, i);
        break;
    case JG_TOWERS:
        count = 2;
        level = 75;
        team[0] = UniformRoll(2) ? SPECIES_LUGIA : SPECIES_HO_OH;
        team[1] = team[0] == SPECIES_LUGIA ? SPECIES_HO_OH : SPECIES_LUGIA;
        break;
    case JG_RED:
        team[0] = SPECIES_PIKACHU;
        team[1] = SPECIES_ESPEON;
        team[2] = SPECIES_SNORLAX;
        team[3] = SPECIES_VENUSAUR;
        team[4] = SPECIES_CHARIZARD;
        team[5] = SPECIES_BLASTOISE;
        break;
    }
    u32 dragons = 0;
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &party[i];
        Generate(mon, team[i], id == JG_RED ? redLevels[i] : level, ENEMY_MON, TRUE, NULL);
        u32 role = team[i] == SPECIES_DRAGONITE ? dragons++ : 0;
        for (u32 j = 0; j < ARRAY_COUNT(sJohtoSets); j++)
        {
            const struct JohtoSet *set = &sJohtoSets[j];
            if (set->species != team[i])
                continue;
            if (role)
            {
                role--;
                continue;
            }
            SetMonData(mon, MON_DATA_HELD_ITEM, &set->item);
            for (u32 k = 0; k < MAX_MON_MOVES; k++)
            {
                const u16 *options = set->moves[k];
                SetMonMoveSlot(mon, options[options[1] ? Roll(2) : 0], k);
            }
            break;
        }
    }
    return count;
}

static u32 BuildTeam(u32 floor, struct Pokemon *party, bool32 replay)
{
    static const u8 finale[] = {5,5,3,6,1};
    // Blue's last three slots follow his FireRed starter in all three encounters.
    static const u8 blueVariants[][3] = {
        {SPECIES_ARCANINE, SPECIES_EXEGGUTOR, SPECIES_BLASTOISE},
        {SPECIES_GYARADOS, SPECIES_ARCANINE, SPECIES_VENUSAUR},
        {SPECIES_EXEGGUTOR, SPECIES_GYARADOS, SPECIES_CHARIZARD},
    };
    u32 level = RunLevel(floor);
    bool32 boss = floor >= RUN_GAUNTLET || floor % RUN_STAGE_SIZE == 0;
    sRandom = LocalRandomSeed(RUN.seed + floor * 0x85EBCA6B);
    if (!boss && (RunIsJohto() || RunIsHoenn()))
    {
        bool32 hoenn = RunIsHoenn();
        u32 trainer = hoenn ? RunHoennTrainerAt(floor) : RunJohtoTrainerAt(RUN.seed, floor);
        gRunOpponent = (hoenn ? HOENN_TRAINER_BASE : JOHTO_TRAINER_BASE) + trainer;
        gRunTrainer = Roll(2);
        u16 order[3 * ARRAY_COUNT(gJohtoTrainers[0].families)];
        _Static_assert(ARRAY_COUNT(order) >= ARRAY_COUNT(gHoennTrainers[0].families), "Hoenn family order");
        u32 size = hoenn ? OrderHoennFamilies(order, trainer, floor) : OrderJohtoFamilies(order, trainer);
        struct EnemyPick team[PARTY_SIZE];
        u32 count = PlanEnemyTeam(team, order, size, level, FALSE, floor);
        bool32 strong = count <= 2 + (level > 25) + (level > 54);
        for (u32 i = 0; i < count; i++)
            Generate(&party[i], team[i].species, team[i].level, ENEMY_MON, strong, NULL);
        return count;
    }
    u32 id = gRunOpponent = boss ? RunBoss(floor) : Roll(BROCK);
    const struct Encounter *enc = &gRunOpponents[id];
    u32 count;
    gRunTrainer = enc->trainer;
    if (id == PROF_OAK || id == JG_OAK)
    {
        u8 order[PARTY_SIZE];
        for (u32 i = 0; i < PARTY_SIZE; i++)
            order[i] = i;
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            u32 j = i + UniformRoll(PARTY_SIZE - i);
            const struct OakPartner *oak = &RUN.oakTeam[order[j]];
            order[j] = order[i];
            Generate(&party[i], OakEvolution(oak->species), level, ENEMY_MON, TRUE, oak);
        }
        return PARTY_SIZE;
    }
    if (RunIsHoennFinale(id))
        return BuildHoennFinale(party, id);
    if (RunIsJohtoFinale(id))
        return BuildJohtoFinale(party, id, level);
    if (!boss)
    {
        const u16 *ids = sTrainers[id];
        u32 n = 0;
        while (ids[n])
            n++;
        gRunTrainer = ids[Roll(n)];
    }

    u16 pool[ARRAY_COUNT(enc->pool)];
    memcpy(pool, enc->pool, sizeof(pool));
    u32 size = 0;
    while (size < ARRAY_COUNT(pool) && pool[size])
        size++;
    if (id == ANNE || id == BLUE_SILPH || id == CHAMPION)
    {
        const u8 *variant = blueVariants[RUN.seed % ARRAY_COUNT(blueVariants)];
        if (id != CHAMPION)
            pool[0] = variant[2];
        if (id != ANNE)
        {
            pool[3] = variant[0];
            pool[4] = variant[1];
        }
        if (id == CHAMPION)
            pool[5] = variant[2];
        else if (id == BLUE_SILPH)
            size = 5;
    }
    if (id == JB_SILVER)
        pool[0] = RunSilverStarter(RUN.seed);
    if (id == HB_MAY)
    {
        static const u16 starters[] = {SPECIES_SCEPTILE, SPECIES_BLAZIKEN, SPECIES_SWAMPERT};
        pool[0] = starters[UniformRoll(ARRAY_COUNT(starters))];
    }
    u16 roster[ARRAY_COUNT(enc->pool)];
    memcpy(roster, pool, sizeof(roster));
    u32 rosterSize = size;
    if (RunIsHoennBoss(id))
        size = OrderHoennBoss(pool, roster, size, floor, id);
    else if (RunIsJohtoBoss(id))
        size = OrderJohtoBoss(pool, roster, size, level, id);
    else
        size = OrderFamilies(pool, size, id);
    struct EnemyPick team[PARTY_SIZE];
    if (floor >= RUN_GAUNTLET)
    {
        // Keep three familiar partners, then rotate one attacker and one support.
        if (id == ACE_M || id == ACE_F)
        {
            static const u8 partners[2][2][3] = {
                {{SPECIES_TAUROS, SPECIES_RHYDON, SPECIES_GYARADOS},
                 {SPECIES_STARMIE, SPECIES_BLASTOISE, SPECIES_ARCANINE}},
                {{SPECIES_EXEGGUTOR, SPECIES_VENUSAUR, SPECIES_STARMIE},
                 {SPECIES_GENGAR, SPECIES_NINETALES, SPECIES_JYNX}},
            };
            for (u32 i = 0; i < 2; i++)
                pool[3 + i] = partners[id - ACE_M][i][Roll(3)];
        }
        count = finale[id - ACE_M];
        for (u32 i = 0; i < count; i++)
        {
            u32 bonus = i == 0 ? 2 : (RunSpeciesPower(pool[i], level) <= 110);
            team[i] = (struct EnemyPick){pool[i], level + bonus};
        }
    }
    else
        count = PlanEnemyTeam(team, pool, size, level, boss, floor);

    // Two real opponents are needed for the first two boss offers, even
    // when an early ace would otherwise use the entire power budget.
    if (boss && floor < RUN_GAUNTLET && !RunIsHoennBoss(id))
    {
        bool32 hasPartner = FALSE;
        for (u32 i = 1; i < count; i++)
            if (id == SLEEPER || id == JB_SUDOWOODO
                || BossPartnerKey(id, team[i].species) != BossPartnerKey(id, team[0].species))
                hasPartner = TRUE;
        if (!hasPartner)
        {
            // Replace a duplicate if the team consists entirely of the ace family.
            count = max(2, count);
            u32 partner = roster[id == SLEEPER ? 0 : 1];
            if (RunIsJohtoBoss(id))
            {
                partner = pool[1];
                for (u32 i = 1; i < size; i++)
                    if (BossPartnerKey(id, JohtoBossStage(id, pool[i], level)) != BossPartnerKey(id, team[0].species))
                    {
                        partner = pool[i];
                        break;
                    }
            }
            team[count - 1] = (struct EnemyPick){JohtoBossStage(id, partner, level), level};
        }
    }

    u32 explosiveSlots = level < 35 ? 1 : 2;
    bool32 strong = boss || count <= 2 + (level > 25) + (level > 54);
    for (u32 i = 0; i < count; i++)
    {
        u32 species = team[i].species, lvl = team[i].level;
        struct Pokemon *mon = &party[i];
        Generate(mon, species, lvl, replay ? BOSS_REPLAY : ENEMY_MON, strong, NULL);
        if (id == JB_PETREL && explosiveSlots && Roll(2))
        {
            const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(species);
            u32 move = MOVE_NONE;
            for (u32 j = 0; list[j].move != LEVEL_UP_MOVE_END && list[j].level <= lvl; j++)
                if (list[j].move == MOVE_SELF_DESTRUCT || list[j].move == MOVE_EXPLOSION)
                    move = list[j].move;
            if (move)
            {
                u32 slot = 0;
                while (slot < MAX_MON_MOVES - 1 && GetMonData(mon, MON_DATA_MOVE1 + slot))
                    slot++;
                SetMonMoveSlot(mon, move, slot);
                explosiveSlots--;
            }
        }
        u16 item = ITEM_NONE;
        if (id == JB_SUDOWOODO)
            item = ITEM_HARD_STONE;
        else if (id == SLEEPER)
            item = ITEM_LEFTOVERS;
        else if (id == GHOST_BOSS && i == 0)
            item = ITEM_THICK_CLUB;
        else if (boss && Roll(100) < 15)
            item = lvl < 20 ? ITEM_ORAN_BERRY : ITEM_SITRUS_BERRY;
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    }
    if (replay)
        BossOffers(id, party, count, roster, rosterSize);
    return count;
}

void RunGenerateEnemy(void)
{
    ZeroEnemyPartyMons();
    gPartiesCount[B_TRAINER_OPPONENT_A] = BuildTeam(RUN.floor, gParties[B_TRAINER_OPPONENT_A], FALSE);
}
