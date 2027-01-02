#include "global.h"
#include "bg.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "battle.h"
#include "battle_main.h"
#include "credits_frlg.h"
#include "data.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "field_screen_effect.h"
#include "hall_of_fame_frlg.h"
#include "international_string_util.h"
#include "item.h"
#include "item_menu.h"
#include "main_menu.h"
#include "m4a.h"
#include "menu.h"
#include "money.h"
#include "move.h"
#include "naming_screen.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "run_hoenn.h"
#include "save.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "shop.h"
#include "sound.h"
#include "string_util.h"
#include "trainer_pokemon_sprites.h"
#include "constants/abilities.h"
#include "constants/characters.h"
#include "constants/game_stat.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/trainers.h"

#include "data/run/scenes.h"

enum Screen {
    INTRO, OVERWRITE, DRAFT_SAVE, PICK, ACCEPT, REPLACE, DISCARD, SAVE_FIGHT,
    LAUNCH, BUSY, WILD_EVOLUTION, SETTLE, LEVELS, LEARN, PAY, REPORT, REWARD, ITEM_PICK, TUTOR_DONE,
    MART, SHOP, PREP, CONFIRM, FINISH, RESULT, REGION, SAVE_ERROR, FULL_BAG, INVALID,
    SAVE_WIN, SAVE_CHOICE, OPEN_CHOICE, SAVE_PREP, TUTOR_PARTY, SAVE_ITEM, ITEM_RECEIPT, CONFIRM_MOVE, ITEM_SAVED, TUTOR_LIST, TUTOR_CONFIRM,
    CONFIRM_SKIP, RETURNED_ITEM, NAME_DONE, SAVE_RECRUIT, OAK_INTRO, SAVE_TUTOR, TUTOR_EMPTY, DUPE_NOTICE, TYROGUE_CHOICE,
    SAVE_MENU, CONFIRM_REGION, SAVE_RETIRE
};
enum ReportSound { REPORT_SAVED, REPORT_HEALING, REPORT_EXP, REPORT_DONE };
struct RunUi {
    u8 screen, cursor, count, window, pick, replace, slot, retry;
    u16 pic, newMove, prize, secondPic;
    u8 previewIndex, previewFrames;
    struct RunBonuses bonuses;
    u32 target[PARTY_SIZE];
    struct RunRewards rewards;
    u32 earned[PARTY_SIZE];
    bool8 stats, team, dirty;
    u8 tutorCursor;
    struct RunTutorList tutor;
    u8 learnIndex;
    u16 delivery, pickup, returnedItem, duplicated;
    MainCallback next;
    bool8 gainedLevel, gainedExp;
    u8 reportSound, expFrames;
    u8 returnScreen, returnCursor;
    bool8 giveNickname;
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    u16 pendingEvolution[PARTY_SIZE];
    u8 scene;
    bool8 settling;
};
static EWRAM_DATA struct RunUi sUi = {};
#define UI sUi
#define T(x) COMPOUND_STRING(x)

// A region cannot start or resume until it has a schedule generator.
struct RunRegionConfig
{
    const u8 *name, *intro, *heading, *labHeading;
    void (*shuffle)(void);
    u16 lab;
    u8 x, y, firstFinale;
};

static const struct RunRegionConfig sRegions[] = {
    [RUN_REGION_KANTO] = {
        .name = T("Kanto"),
        .intro = T("Kanto region!"),
        .heading = T("{COLOR BLUE}KANTO"),
        .shuffle = RunShuffle,
        .labHeading = T("{COLOR BLUE}OAK'S LAB"),
        .firstFinale = PROF_OAK,
        .lab = MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB,
        .x = 6, .y = 6,
    },
    [RUN_REGION_JOHTO] = {
        .name = T("Johto"),
        .intro = T("A new adventure in Johto!"),
        .heading = T("{COLOR BLUE}JOHTO"),
        .shuffle = RunShuffle,
        .labHeading = T("{COLOR BLUE}ELM'S LAB"),
        .firstFinale = JG_OAK,
        .lab = MAP_NEW_BARK_TOWN_LAB,
        .x = 7, .y = 6,
    },
    [RUN_REGION_HOENN] = {
        .name = T("Hoenn"),
        .intro = T("A new adventure in Hoenn!"),
        .heading = T("{COLOR BLUE}HOENN"),
        .labHeading = T("{COLOR BLUE}BIRCH'S LAB"),
        .firstFinale = HG_BRANDON,
        .shuffle = RunShuffle,
        // Emerald story maps are absent from the FireRed map table.
        .lab = MAP_RUN_STAGE,
        .x = 7, .y = 6,
    },
};
_Static_assert(ARRAY_COUNT(sRegions) == RUN_REGION_COUNT, "Register every released region");

_Static_assert(GAME_STAT_REGION_WINS_START + RUN_REGION_COUNT <= NUM_USED_GAME_STATS, "Reserve a win counter for each region");
_Static_assert(NUM_USED_GAME_STATS <= NUM_GAME_STATS, "Game stats must fit the save");

bool32 RunRegionEnabled(u32 region)
{
    return region < ARRAY_COUNT(sRegions) && sRegions[region].shuffle != NULL;
}

u32 RunBoss(u32 floor)
{
    if (floor >= RUN_GAUNTLET)
    {
        u32 region = RunRegionEnabled(RUN.region) ? RUN.region : RUN_REGION_KANTO;
        return sRegions[region].firstFinale + floor - RUN_GAUNTLET;
    }
    return RUN.bosses[(floor - 1) / RUN_STAGE_SIZE];
}

static const u16 sStock[] = {
    ITEM_FULL_HEAL, ITEM_HYPER_POTION, ITEM_MAX_POTION, ITEM_FULL_RESTORE,
    ITEM_REVIVE, ITEM_MAX_REVIVE, ITEM_RARE_CANDY, ITEM_LINKING_CORD,
    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE,
    ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_NONE
};
static const u16 sJohtoStock[] = {
    ITEM_FULL_HEAL, ITEM_HYPER_POTION, ITEM_MAX_POTION, ITEM_FULL_RESTORE,
    ITEM_REVIVE, ITEM_MAX_REVIVE, ITEM_RARE_CANDY, ITEM_LINKING_CORD,
    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE,
    ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_KINGS_ROCK, ITEM_METAL_COAT,
    ITEM_DRAGON_SCALE, ITEM_UPGRADE, ITEM_NONE
};
static const u16 sHoennStock[] = {
    ITEM_FULL_HEAL, ITEM_HYPER_POTION, ITEM_MAX_POTION, ITEM_FULL_RESTORE,
    ITEM_REVIVE, ITEM_MAX_REVIVE, ITEM_RARE_CANDY, ITEM_LINKING_CORD,
    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE,
    ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_DRAGON_SCALE, ITEM_DEEP_SEA_TOOTH,
    ITEM_DEEP_SEA_SCALE, ITEM_NONE
};
static const u16 sMachines[] = {
    ITEM_TM01, ITEM_TM02, ITEM_TM03, ITEM_TM04, ITEM_TM05, ITEM_TM06, ITEM_TM07, ITEM_TM08, ITEM_TM09, ITEM_TM10,
    ITEM_TM11, ITEM_TM12, ITEM_TM13, ITEM_TM14, ITEM_TM15, ITEM_TM16, ITEM_TM17, ITEM_TM18, ITEM_TM19, ITEM_TM20,
    ITEM_TM21, ITEM_TM22, ITEM_TM23, ITEM_TM24, ITEM_TM25, ITEM_TM26, ITEM_TM27, ITEM_TM28, ITEM_TM29, ITEM_TM30,
    ITEM_TM31, ITEM_TM32, ITEM_TM33, ITEM_TM34, ITEM_TM35, ITEM_TM36, ITEM_TM37, ITEM_TM38, ITEM_TM39, ITEM_TM40,
    ITEM_TM41, ITEM_TM42, ITEM_TM43, ITEM_TM44, ITEM_TM45, ITEM_TM46, ITEM_TM47, ITEM_TM48, ITEM_TM49, ITEM_TM50, ITEM_NONE
};

// Experience, evolution and prizes still need the defeated floor until Pay.
// Only the scenery and music look ahead while those results are settling.
static u32 StageBoss(void)
{
    return RunBoss(RUN.floor + UI.settling);
}

static bool32 InBirchLab(void)
{
    return RunIsHoenn() && ((RUN.floor == 1 && !UI.settling) || UI.screen == PICK || UI.screen == NAME_DONE);
}

// The FireRed map table has no Hoenn headers. Keep both tracks with
// the same opponent ID used by the field backdrop and battle terrain.
static const struct
{
    u16 setup, battle;
} sHoennMusic[HG_END - HB_FIRST] = {
    [HB_ROXANNE - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_BRAWLY - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_WATTSON - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_FLANNERY - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_NORMAN - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_WINONA - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_TATE_LIZA - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_JUAN - HB_FIRST] = {MUS_GYM, MUS_VS_GYM_LEADER},
    [HB_SIDNEY - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_ELITE_FOUR},
    [HB_PHOEBE - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_ELITE_FOUR},
    [HB_GLACIA - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_ELITE_FOUR},
    [HB_DRAKE - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_ELITE_FOUR},
    [HB_MAXIE - HB_FIRST] = {MUS_AQUA_MAGMA_HIDEOUT, MUS_VS_AQUA_MAGMA_LEADER},
    [HB_ARCHIE - HB_FIRST] = {MUS_MT_CHIMNEY, MUS_VS_AQUA_MAGMA_LEADER},
    [HB_MAGMA_ADMINS - HB_FIRST] = {MUS_RUSTBORO, MUS_VS_AQUA_MAGMA},
    [HB_AQUA_ADMINS - HB_FIRST] = {MUS_AQUA_MAGMA_HIDEOUT, MUS_VS_AQUA_MAGMA},
    [HB_MAY - HB_FIRST] = {MUS_ROUTE110, MUS_VS_RIVAL},
    [HB_WALLY - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_RIVAL},
    [HB_WINSTRATES - HB_FIRST] = {MUS_ROUTE110, MUS_VS_TRAINER},
    [HB_KECLEON - HB_FIRST] = {MUS_ROUTE120, MUS_VS_WILD},
    [HG_BRANDON - HB_FIRST] = {MUS_B_PYRAMID_TOP, MUS_VS_REGI},
    [HG_WALLACE - HB_FIRST] = {MUS_VICTORY_ROAD, MUS_VS_CHAMPION},
    [HG_DEOXYS - HB_FIRST] = {MUS_RG_ENCOUNTER_DEOXYS, MUS_RG_VS_DEOXYS},
    [HG_WEATHER - HB_FIRST] = {MUS_ABNORMAL_WEATHER, MUS_VS_KYOGRE_GROUDON},
    [HG_STEVEN - HB_FIRST] = {MUS_CAVE_OF_ORIGIN, MUS_VS_CHAMPION},
    [HG_RAYQUAZA - HB_FIRST] = {MUS_RAYQUAZA_APPEARS, MUS_VS_RAYQUAZA},
};

u16 RunSetupMusic(void)
{
    static const u16 locations[] = {
        [BROCK] = MAP_PEWTER_CITY_GYM,
        [MISTY] = MAP_CERULEAN_CITY_GYM,
        [SURGE] = MAP_VERMILION_CITY_GYM,
        [ERIKA] = MAP_CELADON_CITY_GYM,
        [KOGA] = MAP_FUCHSIA_CITY_GYM,
        [SABRINA] = MAP_SAFFRON_CITY_GYM,
        [BLAINE] = MAP_CINNABAR_ISLAND_GYM,
        [VIRIDIAN] = MAP_VIRIDIAN_CITY_GYM,
        [HIDEOUT] = MAP_ROCKET_HIDEOUT_B4F,
        [SILPH] = MAP_SILPH_CO_11F,
        [ANNE] = MAP_SSANNE_2F_CORRIDOR,
        [BLUE_SILPH] = MAP_SILPH_CO_7F,
        [LORELEI] = MAP_POKEMON_LEAGUE_LORELEIS_ROOM,
        [BRUNO] = MAP_POKEMON_LEAGUE_BRUNOS_ROOM,
        [AGATHA] = MAP_POKEMON_LEAGUE_AGATHAS_ROOM,
        [LANCE] = MAP_POKEMON_LEAGUE_LANCES_ROOM,
        [KOICHI] = MAP_SAFFRON_CITY_DOJO,
        [SLEEPER] = MAP_ROUTE12,
        [GHOST_BOSS] = MAP_POKEMON_TOWER_6F,
        [PROF_OAK] = MAP_PALLET_TOWN,
        [ACE_M] = MAP_VIRIDIAN_CITY_GYM,
        [ACE_F] = MAP_CELADON_CITY_GYM,
        [BIRDS] = MAP_SEAFOAM_ISLANDS_B4F, // Articuno leads the trio.
        [CHAMPION] = MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM,
        [FINAL_BOSS] = MAP_CERULEAN_CAVE_B1F,
    };
    u32 boss = StageBoss();
    if (InBirchLab())
        return MUS_BIRCH_LAB;
    if (RunIsHoennBoss(boss) || RunIsHoennFinale(boss))
        return sHoennMusic[boss - HB_FIRST].setup;
    if (RunIsJohtoFinale(boss))
    {
        static const u16 music[] = {MUS_RG_PALLET, MUS_RG_VICTORY_ROAD, MUS_HG_POKEMON_LEAGUE,
            MUS_RG_GYM, MUS_HG_BELL_TOWER, MUS_HG_ICE_PATH};
        return music[boss - JG_OAK];
    }
    if (RunIsJohtoBoss(boss))
    {
        static const u16 locationsJohto[JB_COUNT] = {
            [JB_FALKNER - JB_FIRST] = MUS_HG_VIOLET,
            [JB_BUGSY - JB_FIRST] = MUS_HG_AZALEA,
            [JB_WHITNEY - JB_FIRST] = MUS_HG_GOLDENROD,
            [JB_MORTY - JB_FIRST] = MUS_HG_ECRUTEAK,
            [JB_CHUCK - JB_FIRST] = MUS_HG_CIANWOOD,
            [JB_JASMINE - JB_FIRST] = MUS_HG_LIGHTHOUSE,
            [JB_PRYCE - JB_FIRST] = MUS_HG_ICE_PATH,
            [JB_CLAIR - JB_FIRST] = MUS_HG_DRAGONS_DEN,
            [JB_WILL - JB_FIRST] = MUS_HG_POKEMON_LEAGUE,
            [JB_KOGA - JB_FIRST] = MUS_HG_POKEMON_LEAGUE,
            [JB_BRUNO - JB_FIRST] = MUS_HG_POKEMON_LEAGUE,
            [JB_KAREN - JB_FIRST] = MUS_HG_POKEMON_LEAGUE,
            [JB_ARCHER - JB_FIRST] = MUS_HG_TEAM_ROCKET_HQ,
            [JB_ARIANA - JB_FIRST] = MUS_HG_TEAM_ROCKET_HQ,
            [JB_PROTON - JB_FIRST] = MUS_HG_TEAM_ROCKET_HQ,
            [JB_PETREL - JB_FIRST] = MUS_HG_TEAM_ROCKET_HQ,
            [JB_EUSINE - JB_FIRST] = MUS_HG_BURNED_TOWER,
            [JB_KIMONO_GIRLS - JB_FIRST] = MUS_HG_DANCE_THEATER,
            [JB_SUDOWOODO - JB_FIRST] = MUS_HG_NATIONAL_PARK,
            [JB_RED_GYARADOS - JB_FIRST] = MUS_HG_ROUTE38,
            [JB_SILVER - JB_FIRST] = MUS_RG_VICTORY_ROAD,
        };
        return locationsJohto[boss - JB_FIRST];
    }
    u16 map = boss >= BROCK && boss < ARRAY_COUNT(locations) ? locations[boss] : sRegions[RUN.region].lab;
    return Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map))->music;
}

// PREP stays active while the native party, summary and bag menus take over.
u16 RunMenuMusic(void)
{
    switch (UI.screen)
    {
    case REGION: case CONFIRM_REGION: case SAVE_MENU:
        return RUN.phase == RUN_PREP || RUN.phase == RUN_REWARD ? RunSetupMusic() : MUS_NONE;
    case PREP:
    case CONFIRM:
    case REWARD:
    case ITEM_PICK:
    case ITEM_RECEIPT:
    case RETURNED_ITEM:
        return RunSetupMusic();
    default:
        return MUS_NONE;
    }
}

u16 RunBattleMusic(u32 opponent)
{
    if (RunIsHoennBoss(opponent) || RunIsHoennFinale(opponent))
        return sHoennMusic[opponent - HB_FIRST].battle;
    if (RunIsHoennTrainer(opponent))
    {
        u32 trainer = opponent - HOENN_TRAINER_BASE;
        if (trainer == HT_MAGMA || trainer == HT_AQUA || trainer == HT_MAGMA_PAIR || trainer == HT_AQUA_PAIR)
            return MUS_VS_AQUA_MAGMA;
        return MUS_VS_TRAINER;
    }
    if (opponent >= JB_FALKNER && opponent <= JB_KAREN)
        return MUS_RG_VS_GYM_LEADER;
    if ((opponent >= BROCK && opponent <= VIRIDIAN) || (opponent >= LORELEI && opponent <= LANCE))
        return MUS_RG_VS_GYM_LEADER;
    switch (opponent)
    {
    case JB_SUDOWOODO: case JB_RED_GYARADOS:
    case SLEEPER: case GHOST_BOSS: return MUS_RG_VS_WILD;
    case JG_LEADERS: return MUS_RG_VS_GYM_LEADER;
    case JG_TOWERS: case BIRDS: return MUS_RG_VS_LEGEND;
    case JG_LANCE: case JG_RED:
    case CHAMPION: return MUS_RG_VS_CHAMPION;
    case FINAL_BOSS: return MUS_RG_VS_MEWTWO;
    default: return MUS_RG_VS_TRAINER;
    }
}

u32 RunPrice(u32 item)
{
    if (RunIsJohto() && item >= ITEM_TM01 && item <= ITEM_TM50)
    {
        static const u16 prices[] = {
            3500, 2000, 3500, 3500, 2000, 3500, 3500, 2000, 2000, 3500,
            2000, 2000, 2000, 6000, 6000, 3500, 3500, 2000, 3500, 2000,
            2000, 6000, 3500, 3500, 6000, 6000, 3500, 3500, 6000, 6000,
            2000, 3500, 3500, 3500, 3500, 6000, 2000, 6000, 2000, 2000,
            3500, 3500, 3500, 3500, 2000, 2000, 3500, 3500, 3500, 3500,
        };
        _Static_assert(ARRAY_COUNT(prices) == ITEM_TM50 - ITEM_TM01 + 1, "Johto TM prices");
        return prices[item - ITEM_TM01];
    }
    switch (item)
    {
    case ITEM_FULL_HEAL: return 400;
    case ITEM_HYPER_POTION: return 800;
    case ITEM_MAX_POTION: return 1200;
    case ITEM_FULL_RESTORE: return 1800;
    case ITEM_REVIVE: return 1500;
    case ITEM_MAX_REVIVE: return 3000;
    case ITEM_RARE_CANDY: return 4000;
    case ITEM_DEEP_SEA_TOOTH: case ITEM_DEEP_SEA_SCALE:
        return RunIsHoenn() ? 3000 : 0;
    case ITEM_DRAGON_SCALE:
        return RunIsHoenn() || RunIsJohto() ? 3000 : 0;
    case ITEM_KINGS_ROCK: case ITEM_METAL_COAT: case ITEM_UPGRADE:
        return RunIsJohto() ? 3000 : 0;
    case ITEM_LINKING_CORD: case ITEM_FIRE_STONE: case ITEM_WATER_STONE:
    case ITEM_THUNDER_STONE: case ITEM_LEAF_STONE: case ITEM_MOON_STONE:
    case ITEM_SUN_STONE: return 2500;
    case ITEM_TM13: case ITEM_TM24: case ITEM_TM26: case ITEM_TM29:
    case ITEM_TM30: case ITEM_TM35: case ITEM_TM36: return 6000;
    case ITEM_TM05: case ITEM_TM07: case ITEM_TM11: case ITEM_TM12:
    case ITEM_TM18: case ITEM_TM20: case ITEM_TM37: case ITEM_TM41:
    case ITEM_TM45: case ITEM_TM48: case ITEM_TM49: return 2000;
    default: return (item >= ITEM_TM01 && item <= ITEM_TM50) ? 3500 : 0;
    }
}

static void Go(enum Screen screen)
{
    UI.screen = screen;
    UI.cursor = UI.count = UI.stats = UI.team = 0;
    UI.dirty = TRUE;
}

static void ConfirmSkip(void)
{
    UI.returnScreen = UI.screen;
    UI.returnCursor = UI.cursor;
    Go(CONFIRM_SKIP);
}

static void CancelSkip(void)
{
    Go(UI.returnScreen);
    UI.cursor = UI.returnCursor;
}

static void InitUi(void)
{
    memset(&UI, 0, sizeof(UI));
    UI.window = WINDOW_NONE;
    UI.pic = UI.secondPic = MAX_SPRITES;
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_FAST;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
}

static const u16 sMilestoneFlags[] = {
    B_FLAG_BADGE_BOOST_ATTACK, B_FLAG_BADGE_BOOST_DEFENSE, B_FLAG_BADGE_BOOST_SPATK,
    B_FLAG_BADGE_BOOST_SPDEF, B_FLAG_BADGE_BOOST_SPEED,
};

void RunAwardMilestone(u32 floor)
{
    if (floor && floor % 5 == 0 && floor / 5 <= ARRAY_COUNT(sMilestoneFlags))
        FlagSet(sMilestoneFlags[floor / 5 - 1]);
}

static void RestoreMilestones(u32 wins)
{
    // Older runs stored these boosts as badges. Rebuild them from completed fights.
    for (u32 i = 0; i < NUM_BADGES; i++)
        FlagClear(FLAG_BADGE01_GET + i);
    for (u32 i = 0; i < ARRAY_COUNT(sMilestoneFlags); i++)
        FlagClear(sMilestoneFlags[i]);
    for (u32 floor = 5; floor <= wins; floor += 5)
        RunAwardMilestone(floor);
}

static void ClearRun(void)
{
    memset(&RUN, 0, sizeof(RUN));
    // The field callback still needs the version marker with no active run.
    RUN.version = RUN_VERSION;
    ZeroPlayerPartyMons();
    ClearBag();
    SetMoney(&gSaveBlock1Ptr->money, 0);
    RestoreMilestones(0);
}

void RunChooseRegion(void)
{
    InitUi();
    ClearRun();
    Go(gDifferentSaveFile && gSaveFileStatus == SAVE_STATUS_OK ? OVERWRITE : REGION);
}

bool32 RunStartRegion(u32 region)
{
    if (!RunRegionEnabled(region))
        return FALSE;

    InitUi();
    ClearRun();
    RUN.region = region;
    RUN.phase = RUN_DRAFT;
    RUN.floor = 1;
    sRegions[region].shuffle();
    FlagSet(FLAG_SYS_POKEMON_GET);

    Go(INTRO);
    return TRUE;
}

bool32 RunCanContinue(void)
{
    return RUN.version == RUN_VERSION && RunRegionEnabled(RUN.region)
        && RUN.floor >= 1 && RUN.floor <= RUN_END
        && RUN.phase >= RUN_DRAFT && RUN.phase < RUN_PHASE_COUNT
        && (!RunIsHoenn() || RunHoennScheduleValid());
}

// The title can read legacy victories before Continue persists them.
u32 RunRegionWins(u32 region)
{
    if (!RunRegionEnabled(region))
        return 0;
    u32 wins = GetGameStat(GAME_STAT_REGION_WINS_START + region);
    if (!wins && RUN.region == region && RUN.phase == RUN_WON && RUN.floor == RUN_END
        && RunCanContinue() && GetGameStat(GAME_STAT_ENTERED_HOF))
        return 1;
    return wins;
}

void RunContinue(void)
{
    InitUi();
    // Retirement saves an empty slot so Continue cannot revive the old party.
    if (RUN.version == RUN_VERSION && RUN.phase == 0 && RUN.floor == 0)
    {
        Go(REGION);
        return;
    }
    if (!RunCanContinue())
    {
        RUN.version = RUN_VERSION;
        RUN.phase = 0;
        Go(INVALID);
        return;
    }
    SetGameStat(GAME_STAT_REGION_WINS_START + RUN.region, RunRegionWins(RUN.region));
    RestoreMilestones(RUN.floor - 1);
    // Older 30-battle saves have no schedule. Derive it from their original seed.
    if (!RUN.wildSlots)
        RunSeedWild();
    switch (RUN.phase)
    {
    case RUN_WILD: Go(LAUNCH); break;
    case RUN_DRAFT:
        RunGenerateOffers();
        Go(PICK);
        break;
    case RUN_READY: Go(RUN.floor == RUN_GAUNTLET && !RunIsHoenn() ? OAK_INTRO : LAUNCH); break;
    case RUN_WON: case RUN_LOST: Go(REGION); break;
    case RUN_PREP: Go(PREP); break;
    case RUN_REWARD: Go(REWARD); break;
    case RUN_TUTORED: Go(TUTOR_DONE); break;
    case RUN_RECRUIT: case RUN_WILD_RECRUIT: case RUN_ITEM: case RUN_TUTOR: case RUN_MART:
        Go(OPEN_CHOICE);
        break;
    }
}

static void RemovePic(void)
{
    if (UI.pic < MAX_SPRITES)
        FreeAndDestroyMonPicSprite(UI.pic);
    if (UI.secondPic < MAX_SPRITES)
        FreeAndDestroyTrainerPicSprite(UI.secondPic);
    UI.pic = UI.secondPic = MAX_SPRITES;
}

static u32 LeaderScene(u32 species);

// BG3 is the field, independent of the lifetime of any BG0 menu. The
// normal field camera starts at y=40 and pans to y=68 for the compact menu.
static void ShowScene(u32 id)
{
    if (InBirchLab())
        id = SCENE_BIRCH_LAB;
    if (UI.scene == id || id >= ARRAY_COUNT(sScenes) || !sScenes[id].data)
        return;
    UI.scene = id;
    const struct RunScene *scene = &sScenes[id];
    const u32 paletteSize = 10 * PLTT_SIZE_4BPP;
    const u32 mapSize = 30 * 29 * sizeof(u16);
    const u8 *map = (const u8 *)scene->data + paletteSize;
    LoadPalette(scene->data, BG_PLTT_ID(1), paletteSize);
    CopyToBgTilemapBufferRect(3, map, 0, 0, 30, 29);
    LoadBgTiles(3, map + mapSize, scene->size - paletteSize - mapSize, 0);
    CopyBgTilemapBufferToVram(3);
}

static void FramePrep(void)
{
    SetCameraPanningCallback(NULL);
    SetCameraPanning(0, 28);
}

void RunLoadFieldScene(void)
{
    UI.scene = 0;
    if (!RunCanContinue() || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_RUN_STAGE)
        || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_RUN_STAGE))
        return;

    // The stage is a script-free indoor map. Replace its field layers
    // before the first frame of the warp, menu or battle return fade.
    for (u32 bg = 1; bg <= 2; bg++)
    {
        FillBgTilemapBufferRect_Palette0(bg, 0, 0, 0, 32, 32);
        CopyBgTilemapBufferToVram(bg);
    }
    u32 boss = StageBoss();
    ShowScene(boss == JG_LEADERS ? LeaderScene(RunJohtoLeaderAt(RUN.seed, UI.previewIndex)) : boss);
    PlayerTurnInPlace(DIR_NORTH);
    if (UI.screen == PREP)
        FramePrep();
}

static void CloseWindow(bool8 clearVram)
{
    RemovePic();
    if (UI.window != WINDOW_NONE)
    {
        ClearStdWindowAndFrameToTransparent(UI.window, clearVram);
        RemoveWindow(UI.window);
        UI.window = WINDOW_NONE;
    }
}

static void Close(void)
{
    CloseWindow(TRUE);
}

static void Warp(u16 map, u8 x, u8 y, enum Screen screen)
{
    Close();
    Go(screen);
    SetWarpDestination(MAP_GROUP(map), MAP_NUM(map), -1, x, y);
    DoWarp();
}

static void Stage(enum Screen screen)
{
    Warp(MAP_RUN_STAGE, 7, 6, screen);
}

// Continue old checkpoints through a normal map load so no tower NPCs,
// scripts or saved camera positions carry over into the new field.
bool32 RunRedirectCheckpoint(void)
{
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_TRAINER_TOWER_1F)
        || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_TRAINER_TOWER_1F))
        return FALSE;

    if (RunCanContinue() && RUN.floor > 1)
        SetWarpDestination(MAP_GROUP(MAP_RUN_STAGE), MAP_NUM(MAP_RUN_STAGE), -1, 7, 6);
    else
    {
        const struct RunRegionConfig *region = &sRegions[RunRegionEnabled(RUN.region) ? RUN.region : RUN_REGION_KANTO];
        SetWarpDestination(MAP_GROUP(region->lab), MAP_NUM(region->lab), -1, region->x, region->y);
    }
    return TRUE;
}

static void Lab(enum Screen screen)
{
    const struct RunRegionConfig *region = &sRegions[RUN.region];
    Warp(region->lab, region->x, region->y, screen);
}

static void Open(MainCallback next)
{
    UI.next = next;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, 0);
}

static void Draw(void);

static bool32 Save(void)
{
    // Let the saving notice reach the display before the blocking flash write.
    if (UI.dirty)
    {
        Draw();
        return FALSE;
    }
    if (TrySavingData(gDifferentSaveFile ? SAVE_OVERWRITE_DIFFERENT_FILE : SAVE_NORMAL) != SAVE_STATUS_OK)
    {
        UI.retry = UI.screen;
        Go(SAVE_ERROR);
        return FALSE;
    }
    gDifferentSaveFile = FALSE;
    PlaySE(SE_SAVE);
    return TRUE;
}

static void Pay(void);

void RunBattleReturn(void)
{
    // Resolve once, before the victory checkpoint. Save retries cannot copy again.
    UI.duplicated = gBattleOutcome == B_OUTCOME_WON ? RunDuplicateItem(UI.bonuses.dupeItem) : ITEM_NONE;
    if (RUN.phase == RUN_WILD)
    {
        FlagClear(WE_FLAG_NO_RUNNING);
        FlagClear(WE_FLAG_NO_CATCHING);
        if (gBattleOutcome == B_OUTCOME_MON_FLED && RunBeastFlees())
        {
            Go(SAVE_PREP);
            SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
            return;
        }
        if (gBattleOutcome == B_OUTCOME_WON)
        {
            if (RunIsHoenn())
            {
                UI.slot = 0;
                Go(WILD_EVOLUTION);
            }
            else
            {
                HealPlayerParty();
                RUN.phase = RUN_WILD_RECRUIT;
                Go(SAVE_CHOICE);
            }
            SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
            return;
        }
    }
    // Credit the winning party before move prompts, evolution and hatching.
    // Save retries and the later payout must not award the same win again.
    if (gBattleOutcome == B_OUTCOME_WON)
        RunRecordBossWin();

    if (gBattleOutcome != B_OUTCOME_WON)
    {
        RUN.phase = RUN_LOST;
        Go(FINISH);
    }
    else if (RUN.floor == RUN_END)
    {
        // Preserve the winning lineup at its battle levels. Pay and save once.
        UI.rewards = RunCalculateRewards(UI.bonuses);
        Pay();
        // The native ceremony saves both the completed run and its team.
        gHasHallOfFameRecords = GetGameStat(GAME_STAT_ENTERED_HOF) != 0;
        Go(RESULT);
        ResetMapMusic();
        SetMainCallback2(CB2_DoHallOfFameScreenFrlg);
        return;
    }
    else
    {
        UI.settling = TRUE;
        Go(SETTLE);
        if (RUN.floor == 1)
        {
            // The first fight starts in the regional lab. Change maps
            // while the battle is still black, before showing its results.
            SetWarpDestination(MAP_GROUP(MAP_RUN_STAGE), MAP_NUM(MAP_RUN_STAGE), -1, 7, 6);
            WarpIntoMap();
            SetMainCallback2(CB2_LoadMap);
            return;
        }
    }
    SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
}

void RunShopClosed(void)
{
    Go(MART);
}

static const u32 *Growth(struct Pokemon *mon)
{
    return gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate];
}

// Snapshot equipment before battle so switching, fainting and item changes
// cannot remove a bonus or grant a second copy of it.
struct RunBonuses RunHeldBonuses(void)
{
    struct RunBonuses bonuses = {};
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        u16 item = GetMonData(&TEAM[i], MON_DATA_HELD_ITEM);
        enum Ability ability = GetMonAbility(&TEAM[i]);
        if (ability == ABILITY_ITEM_DUPE)
            bonuses.dupeItem = item;
        switch (item)
        {
        case ITEM_NONE:
            if (ability == ABILITY_PICKUP)
                bonuses.pickup = TRUE;
            break;
        case ITEM_LUCKY_EGG: bonuses.luckyEggMask |= 1u << i; break;
        case ITEM_AMULET_COIN: bonuses.amuletCoins++; break;
        case ITEM_EXP_SHARE: bonuses.expShares++; break;
        case ITEM_MACHO_BRACE: bonuses.machoBraces++; break;
        }
    }
    return bonuses;
}

#define LUCKY_EGG_PERCENT 20

u32 RunSlotXp(const struct RunRewards *rewards, struct RunBonuses bonuses, u32 slot)
{
    if (bonuses.luckyEggMask & (1u << slot))
        return rewards->baseXp * (100 + rewards->xpPercent + LUCKY_EGG_PERCENT) / 100;
    return rewards->xp;
}

void RunRecordPayDay(u32 ability)
{
    u32 multiplier = ability == ABILITY_PAYDAY ? 3 : 1;
    UI.bonuses.payDayMultiplier = max(UI.bonuses.payDayMultiplier, multiplier);
}

struct RunRewards RunCalculateRewards(struct RunBonuses bonuses)
{
    struct RunRewards rewards = {};
    bool32 johtoTrainer = RunIsJohtoTrainer(gRunOpponent);
    bool32 hoennTrainer = RunIsHoennTrainer(gRunOpponent);
    bool32 boss = !johtoTrainer && !hoennTrainer && gRunOpponent >= BROCK;
    if (RUN.floor < RUN_END)
        rewards.baseXp = RunXP(RUN.floor + 1) - RunXP(RUN.floor);
    rewards.baseMoney = (600 + RUN.floor * 70) * (boss ? 2 : 1);
    rewards.xpPercent = 10 * bonuses.expShares;
    rewards.moneyPercent = 15 * (bonuses.amuletCoins + bonuses.payDayMultiplier);
    rewards.xp = rewards.baseXp * (100 + rewards.xpPercent) / 100;
    rewards.money = rewards.baseMoney * (100 + rewards.moneyPercent) / 100;

    u32 total = 0;
    for (u32 i = 0; i < NUM_STATS; i++)
        total += RUN.evs[i];
    rewards.stat = hoennTrainer ? gHoennTrainers[gRunOpponent - HOENN_TRAINER_BASE].stat
                  : johtoTrainer ? gJohtoTrainers[gRunOpponent - JOHTO_TRAINER_BASE].stat
                  : gRunOpponents[gRunOpponent].stat;
    u32 gain = (boss ? 20 : 14) * (1 + bonuses.machoBraces);
    if (RUN.floor < RUN_END && total < 510)
        rewards.evGain = min(gain, min(510 - total, 255u - RUN.evs[rewards.stat]));
    return rewards;
}

u32 RunJohtoBossEvolution(u32 species, u32 floor)
{
    if (!RunIsJohto() || !floor || floor >= RUN_END)
        return SPECIES_NONE;
    if (floor < RUN_GAUNTLET && floor % RUN_STAGE_SIZE != 0)
        return SPECIES_NONE;
    if (species == SPECIES_TOGEPI_OMELETTE)
        return SPECIES_TOGETIC_OMELETTE;
    if (species > SPECIES_CELEBI)
        return SPECIES_NONE;
    return gJohtoSpecies[species].bossEvolution;
}

// A Rare Candy and a battle level-up use the same three-way choice.
bool32 RunChooseTyrogueEvolution(u32 slot)
{
    if (!RunIsJohto() || slot >= TEAM_SIZE || GetMonData(&TEAM[slot], MON_DATA_SPECIES) != SPECIES_TYROGUE
        || GetMonData(&TEAM[slot], MON_DATA_LEVEL) < 20)
        return FALSE;
    UI.slot = slot;
    UI.returnScreen = UI.screen;
    Go(TYROGUE_CHOICE);
    return TRUE;
}

u32 RunHoennBossEvolution(u32 species, u32 floor)
{
    if (!RunIsHoenn() || !floor || floor >= RUN_END || (floor < RUN_GAUNTLET && floor % RUN_STAGE_SIZE))
        return SPECIES_NONE;
    switch (species)
    {
    case SPECIES_AZURILL: return SPECIES_MARILL;
    case SPECIES_GOLBAT: return SPECIES_CROBAT;
    case SPECIES_IGGLYBUFF: return SPECIES_JIGGLYPUFF;
    case SPECIES_PICHU: return SPECIES_PIKACHU;
    default: return SPECIES_NONE;
    }
}

void RunHoennRecordFaint(struct Pokemon *mon)
{
    if (!RunIsHoenn() || (RUN.phase != RUN_READY && RUN.phase != RUN_WILD)
        || GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NINCADA)
        return;
    for (u32 i = 0; i < TEAM_SIZE; i++)
        if (mon == &TEAM[i])
            UI.pendingEvolution[i] = SPECIES_SHEDINJA;
}

u32 RunHoennShedinjaTarget(u32 slot)
{
    if (!RunIsHoenn() || slot >= TEAM_SIZE || UI.pendingEvolution[slot] != SPECIES_SHEDINJA)
        return SPECIES_NONE;
    struct Pokemon *mon = &TEAM[slot];
    // The normal Ninjask check enforces both the level and Everstone.
    bool32 cancel = TRUE;
    return GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO) == SPECIES_NINJASK
        ? SPECIES_SHEDINJA : SPECIES_NONE;
}

static void StartLevels(void)
{
    UI.gainedLevel = UI.gainedExp = FALSE;
    UI.slot = UI.learnIndex = 0;
    HealPlayerParty();
    UI.rewards = RunCalculateRewards(UI.bonuses);
    RUN.evs[UI.rewards.stat] += UI.rewards.evGain;
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        struct Pokemon *mon = &TEAM[i];
        RunApplyBank(mon);
        if (GetMonData(mon, MON_DATA_IS_EGG))
        {
            UI.earned[i] = 0;
            continue;
        }
        u32 exp = GetMonData(mon, MON_DATA_EXP);
        u32 award = RunSlotXp(&UI.rewards, UI.bonuses, i);
        UI.earned[i] = min(award, Growth(mon)[MAX_LEVEL] - exp);
        UI.target[i] = exp + UI.earned[i];
        UI.gainedExp |= UI.earned[i] != 0;
    }
    Go(LEVELS);
}

// Pause at each choice. The evolution scene owns any moves taught on evolution.
static void Progress(void)
{
    if (UI.slot >= TEAM_SIZE)
    {
        HealPlayerParty();
        Go(PAY);
        return;
    }
    struct Pokemon *mon = &TEAM[UI.slot];
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        u32 slot = UI.slot++;
        if (UI.pendingEvolution[slot] == SPECIES_TOGETIC_OMELETTE)
        {
            // Consume the first boss win by hatching. Resume at the next
            // party slot when the native hatch scene returns to the field.
            UI.pendingEvolution[slot] = SPECIES_NONE;
            Close();
            gSpecialVar_0x8004 = slot;
            EggHatch();
        }
        return;
    }
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    if (UI.learnIndex)
    {
        const struct LevelUpMove *list = GetSpeciesLevelUpLearnset(GetMonData(mon, MON_DATA_SPECIES));
        while (list[UI.learnIndex - 1].move != LEVEL_UP_MOVE_END)
        {
            struct LevelUpMove entry = list[UI.learnIndex++ - 1];
            if (entry.level == level && GiveMoveToMon(mon, entry.move) == MON_HAS_MAX_MOVES)
            {
                UI.newMove = entry.move;
                Go(LEARN);
                return;
            }
        }
        UI.learnIndex = 0;
        if (RunChooseTyrogueEvolution(UI.slot))
            return;
        bool32 cancel = TRUE;
        enum Species to = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, CHECK_EVO);
        // A fainted Nincada resolves once, after all the XP for this win.
        if (to && UI.pendingEvolution[UI.slot] != SPECIES_SHEDINJA)
        {
            GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &cancel, DO_EVO);
            Close();
            gCB2_AfterEvolution = CB2_ReturnToFieldFadeFromBlack;
            BeginEvolutionScene(mon, to, cancel, UI.slot);
            return;
        }
    }
    const u32 *curve = Growth(mon);
    u32 target = UI.target[UI.slot];
    if (level < MAX_LEVEL && curve[level + 1] <= target)
    {
        UI.gainedLevel = TRUE;
        SetMonData(mon, MON_DATA_EXP, &curve[level + 1]);
        UI.learnIndex = 1;
    }
    else
    {
        SetMonData(mon, MON_DATA_EXP, &target);
        if (UI.pendingEvolution[UI.slot] == SPECIES_SHEDINJA)
            UI.pendingEvolution[UI.slot] = RunHoennShedinjaTarget(UI.slot);
        if (UI.pendingEvolution[UI.slot])
        {
            u32 to = UI.pendingEvolution[UI.slot];
            UI.pendingEvolution[UI.slot] = SPECIES_NONE; // Offer only once per qualifying win.
            CalculateMonStats(mon);
            Close();
            gCB2_AfterEvolution = CB2_ReturnToFieldFadeFromBlack;
            BeginEvolutionScene(mon, to, TRUE, UI.slot);
            return;
        }
        UI.slot++;
    }
    CalculateMonStats(mon);
}

// PAY saves the next battle number before showing any offers. Recruiting
// before a boss still leaves its three-way preparation choice pending.
u32 RunNextPhase(u32 nextFloor, bool32 recruited)
{
    if (!recruited && nextFloor <= RUN_GAUNTLET)
        return RunHasWildEncounter(nextFloor) ? RUN_WILD : RUN_RECRUIT;
    return nextFloor >= RUN_GAUNTLET || nextFloor % RUN_STAGE_SIZE == 0 ? RUN_REWARD : RUN_PREP;
}

// Only numbered boss victories advance Return and Frustration.
void RunRecordBossWin(void)
{
    if (RUN.phase != RUN_READY || !RUN.floor || RUN.floor > RUN_END
        || (RUN.floor < RUN_GAUNTLET && RUN.floor % RUN_STAGE_SIZE != 0))
        return;
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        if (GetMonData(&TEAM[i], MON_DATA_IS_EGG)
            || (GetMonData(&TEAM[i], MON_DATA_SPECIES) == SPECIES_TOGEPI_OMELETTE && RUN.floor == RUN_STAGE_SIZE))
            continue;
        u8 wins = GetMonData(&TEAM[i], MON_DATA_RUN_BOSS_WINS);
        if (wins < 3)
        {
            wins++;
            SetMonData(&TEAM[i], MON_DATA_RUN_BOSS_WINS, &wins);
        }
    }
}

u32 RunFriendshipPower(struct Pokemon *mon, u32 move)
{
    static const u8 power[] = {40, 60, 80, 102};
    u32 wins = GetMonData(mon, MON_DATA_RUN_BOSS_WINS);
    return power[move == MOVE_RETURN ? wins : 3 - wins];
}

static void Pay(void)
{
    u32 id = gRunOpponent;
    u32 before = GetMoney(&gSaveBlock1Ptr->money);
    AddMoney(&gSaveBlock1Ptr->money, UI.rewards.money);
    UI.rewards.money = GetMoney(&gSaveBlock1Ptr->money) - before;
    RunAwardMilestone(RUN.floor);
    UI.prize = (RunIsJohtoTrainer(id) || RunIsHoennTrainer(id)) ? ITEM_NONE : gRunOpponents[id].item;
    if (UI.prize)
        AddBagItem(UI.prize, 1);
    UI.delivery = RunIsHoenn() ? RunScavenge() : RunSantaDelivery();
    if (UI.delivery && !AddBagItem(UI.delivery, 1))
        UI.delivery = ITEM_NONE;
    UI.pickup = UI.bonuses.pickup ? RunPickupItem() : ITEM_NONE;
    if (UI.pickup != ITEM_NONE && !AddBagItem(UI.pickup, 1))
        UI.pickup = ITEM_NONE;
    if (RUN.floor == RUN_END)
    {
        IncrementGameStat(GAME_STAT_REGION_WINS_START + RUN.region);
        RUN.phase = RUN_WON;
        return;
    }
    // Advance once before saving. Retrying a save must never repeat Pay.
    RunUpdateWildSchedule();
    RUN.floor++;
    UI.settling = FALSE;
    RUN.phase = RunNextPhase(RUN.floor, FALSE);
    if (RunCurrentSpecial() == SPECIAL_OMELETTE)
        RUN.phase = RUN_WILD_RECRUIT;
    UI.reportSound = REPORT_SAVED;
    Go(SAVE_WIN);
}

static void StartExpSound(void)
{
    PlaySE(SE_EXP);
    UI.expFrames = 36;
}

// The native EXP bar sound loops until stopped.
static bool32 ExpSoundFinished(void)
{
    if (--UI.expFrames != 0)
        return FALSE;
    m4aSongNumStop(SE_EXP);
    if (UI.gainedLevel)
        PlayFanfare(MUS_LEVEL_UP);
    return TRUE;
}

// Advance once per report frame, independent of page changes and redraws.
static void UpdateReportSound(void)
{
    switch (UI.reportSound)
    {
    case REPORT_SAVED:
        if (!IsSEPlaying() && IsFanfareTaskInactive())
        {
            PlayFanfare(MUS_HEAL);
            UI.reportSound = REPORT_HEALING;
        }
        break;
    case REPORT_HEALING:
        if (IsFanfareTaskInactive() && !IsSEPlaying())
        {
            if (UI.gainedExp)
            {
                StartExpSound();
                UI.reportSound = REPORT_EXP;
            }
            else
                UI.reportSound = REPORT_DONE;
        }
        break;
    case REPORT_EXP:
        if (ExpSoundFinished())
            UI.reportSound = REPORT_DONE;
        break;
    }
}

// The bag and page sounds share SE1 with saving and EXP. SE2 carries fanfares.
static void MenuSound(u16 sound)
{
    if (!IsFanfareTaskInactive())
        PlaySE(sound == SE_SELECT ? SE_RG_BAG_CURSOR : sound);
    else if (IsSEPlaying())
        PlaySE(SE_SELECT);
    else
        PlaySE(sound);
}

static void Print(u32 x, u32 y, const u8 *text)
{
    AddTextPrinterParameterized(UI.window, FONT_NORMAL, text, x, y, TEXT_SKIP_DRAW, NULL);
}

static void Number(u32 x, u32 y, u32 value)
{
    u8 buf[12];
    ConvertIntToDecimalStringN(buf, value, STR_CONV_MODE_LEFT_ALIGN, 7);
    Print(x, y, buf);
}

static void Money(u32 x, u32 y, u32 value)
{
    u8 buf[MAX_MONEY_DIGITS + 2] = {CHAR_CURRENCY};
    ConvertIntToDecimalStringN(buf + 1, value, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
    Print(x, y, buf);
}

static void Row(u32 y, const u8 *text)
{
    if (UI.cursor == UI.count++)
        Print(3, y, T("{COLOR RED}{RIGHT_ARROW}"));
    Print(16, y, text);
}

static const u8 *PartnerName(struct Pokemon *mon)
{
    GetMonNickname(mon, gStringVar1);
    return gStringVar1;
}

static void PartyRow(u32 i)
{
    u32 y = 24 + i * 18;
    Row(y, PartnerName(&TEAM[i]));
    Print(120, y, T("Lv."));
    Number(143, y, GetMonData(&TEAM[i], MON_DATA_LEVEL));
}

static void ShowPic(u32 species, bool32 shiny, u32 pid)
{
    UI.pic = CreateMonPicSprite(species, shiny, pid, TRUE, 185, 60, 15, TAG_NONE);
    if (UI.pic < MAX_SPRITES)
        gSprites[UI.pic].oam.priority = 0;
}

static void DrawDraftTeam(void)
{
    for (u32 i = 0; i < TEAM_SIZE; i++)
    {
        u32 x = 4 + (i % 2) * 110, y = 96 + (i / 2) * 16;
        u8 level[8];
        u8 *end = StringCopy(level, T("Lv."));
        ConvertIntToDecimalStringN(end, GetMonData(&TEAM[i], MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        AddTextPrinterParameterized(UI.window, FONT_SMALL, PartnerName(&TEAM[i]), x, y, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(UI.window, FONT_SMALL, level, x + 70, y, TEXT_SKIP_DRAW, NULL);
    }
}

static void DrawMonStats(struct Pokemon *mon, u32 top)
{
    static const u8 labels[][5] = {_("HP"), _("Atk"), _("Def"), _("Spe"), _("SpA"), _("SpD")};
    const struct NatureInfo *nature = &gNaturesInfo[GetMonData(mon, MON_DATA_HIDDEN_NATURE)];
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        u32 x = 4 + 72 * (i % 3), y = top + 16 * (i / 3);
        u8 colors[] = {TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
        u8 value[5];
        if (i != STAT_HP && nature->statUp != nature->statDown)
        {
            if (i == nature->statUp)
                colors[1] = TEXT_COLOR_RED;
            else if (i == nature->statDown)
                colors[1] = TEXT_COLOR_BLUE;
        }
        ConvertIntToDecimalStringN(value, GetMonData(mon, MON_DATA_MAX_HP + i), STR_CONV_MODE_LEFT_ALIGN, 3);
        AddTextPrinterParameterized3(UI.window, FONT_NORMAL, x, y, colors, TEXT_SKIP_DRAW, labels[i]);
        AddTextPrinterParameterized3(UI.window, FONT_NORMAL, x + 30, y, colors, TEXT_SKIP_DRAW, value);
    }
}

static void PrintFitted(u32 x, u32 y, u32 width, const u8 *text);

static u32 OfferCount(void)
{
    return RUN.phase == RUN_WILD_RECRUIT && RunCurrentSpecial() != SPECIAL_CLONES ? 1 : ARRAY_COUNT(gRunOffers);
}

static void DrawDraft(void)
{
    if (RunCurrentSpecial() == SPECIAL_OMELETTE)
    {
        Print(4, 0, T("{COLOR BLUE}A gift from Prof. Elm!"));
        Row(24, T("Take the Egg"));
        Row(44, T("Keep team"));
        Print(4, 71, T("It needs a spot on your team."));
        if (UI.team)
            DrawDraftTeam();
        else
        {
            Print(4, 90, T("Win a boss battle to hatch it!"));
            Print(4, 115, T("L  Team"));
        }
        return;
    }
    if (RUN.phase == RUN_DRAFT)
    {
        Print(4, 0, sRegions[RUN.region].labHeading);
        Number(74, 0, RUN.draft + 1);
    }
    else
    {
        u32 boss = RunBoss(RUN.floor);
        Print(4, 0, T("{COLOR BLUE}Vs."));
        PrintFitted(25, 0, 70, boss >= VIRIDIAN && boss <= SILPH ? T("Giovanni")
                    : boss == ANNE || boss == BLUE_SILPH ? T("Blue") : gRunOpponents[boss].name);
    }
    if (UI.cursor < OfferCount())
    {
        if (TEAM_SIZE)
            Print(98, 0, UI.team ? T("{COLOR BLUE}L  Back") : T("L  Team"));
        Print(161, 0, UI.stats && !UI.team ? T("R  Moves") : T("R  Stats"));
    }
    u32 special = RunCurrentSpecial();
    for (u32 i = 0; i < OfferCount(); i++)
    {
        Row(16 + 16 * i, special == SPECIAL_CLONES ? PartnerName(&gRunOffers[i])
                                                   : GetSpeciesName(GetMonData(&gRunOffers[i], MON_DATA_SPECIES)));
        if (GetMonData(&gRunOffers[i], MON_DATA_IS_SHINY))
            Print(97, 16 + 16 * i, T("{COLOR RED}Shiny"));
    }
    if (RUN.phase == RUN_RECRUIT || RUN.phase == RUN_WILD_RECRUIT)
        Row(64, T("Keep team"));
    if (RUN.phase == RUN_WILD_RECRUIT && special != SPECIAL_CLONES)
    {
        if (special)
            Print(4, 40, special == SPECIAL_MISSINGNO ? T("No. 000") : gRunSpecials[special].nickname);
        else
            Print(4, 40, T("{COLOR BLUE}Wild Pokémon defeated!"));
    }
    if (UI.cursor < OfferCount())
    {
        u32 held = GetMonData(&gRunOffers[UI.cursor], MON_DATA_HELD_ITEM);
        if (held)
            PrintFitted(83, 64, 61, GetItemName(held));
    }
    if (UI.cursor >= OfferCount())
    {
        DrawDraftTeam();
        return;
    }
    struct Pokemon *mon = &gRunOffers[UI.cursor];
    ShowPic(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_IS_SHINY), GetMonData(mon, MON_DATA_PERSONALITY));
    // Leave the right side of this row clear for the bottom of the sprite.
    Print(4, 80, T("{COLOR BLUE}Ability"));
    PrintFitted(50, 80, 94, gAbilitiesInfo[GetMonAbility(mon)].name);
    if (UI.team)
    {
        DrawDraftTeam();
        return;
    }
    Print(4, 96, gNaturesInfo[GetNature(mon)].name);
    Print(74, 96, T("Lv."));
    Number(94, 96, GetMonData(mon, MON_DATA_LEVEL));
    Print(128, 96, T("HP"));
    Number(154, 96, GetMonData(mon, MON_DATA_HP));
    if (UI.stats)
    {
        DrawMonStats(mon, 112);
        return;
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        Print(4 + 105 * (i % 2), 112 + 16 * (i / 2), GetMoveName(GetMonData(mon, MON_DATA_MOVE1 + i)));
}

static const u8 *MilestoneText(u32 floor)
{
    switch (floor)
    {
    case 5:  return T("{COLOR BLUE}Party Attack +10%!");
    case 10: return T("{COLOR BLUE}Party Defense +10%!");
    case 15: return T("{COLOR BLUE}Party Sp. Atk +10%!");
    case 20: return T("{COLOR BLUE}Party Sp. Def +10%!");
    case 25: return T("{COLOR BLUE}Party Speed +10%!");
    default: return NULL;
    }
}

static void DrawRewardLine(u32 y, const u8 *label, u32 base, u32 percent, u32 total, bool32 money)
{
    u8 bonus[16];
    u8 *end = StringCopy(bonus, T("{COLOR BLUE}+"));
    end = ConvertIntToDecimalStringN(end, percent, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(end, T("%"));
    Print(4, y, label);
    if (money)
    {
        Money(66, y, base);
        Money(166, y, total);
    }
    else
    {
        Number(66, y, base);
        Number(166, y, total);
    }
    Print(111, y, bonus);
    Print(149, y, T("="));
}

static const u8 *ItemEffect(u32 item)
{
    switch (item)
    {
    case ITEM_LEFTOVERS: return T("Restores 1/16 of max HP\nat the end of each turn.");
    case ITEM_QUICK_CLAW: return T("20% chance to move first\nwithin the same priority.");
    case ITEM_SHELL_BELL: return T("Heals the holder for 1/8\nof the damage it deals.");
    case ITEM_FOCUS_BAND: return T("10% chance to survive a\nknockout hit with 1 HP.");
    case ITEM_CHOICE_BAND: return T("+50% Attack. Locks one move\nuntil the holder switches out.");
    case ITEM_SCOPE_LENS: return T("Raises the critical-hit rate\nby one stage.");
    case ITEM_KINGS_ROCK: return T("Eligible attacks have a 10%\nchance to make the foe flinch.");
    case ITEM_BRIGHT_POWDER: return T("Reduces the accuracy of\nincoming moves by 10%.");
    case ITEM_WHITE_HERB: return T("Clears the holder's lowered\nstats once.");
    case ITEM_MENTAL_HERB: return T("Cures the holder's\ninfatuation once.");
    case ITEM_AMULET_COIN: return T("+15% prize money per holder,\neven on the bench.");
    case ITEM_LUCKY_EGG: return T("+20% battle EXP for the\nholder only.");
    case ITEM_EXP_SHARE: return T("+10% party EXP per holder,\neven on the bench.");
    case ITEM_MACHO_BRACE: return T("+100% team EVs per holder.\nHalves the holder's Speed.");
    default:
        StringCopy(gStringVar1, gTypesInfo[GetItemSecondaryId(item)].name);
        StringAppend(gStringVar1, T("-type moves gain 10% power."));
        return gStringVar1;
    }
}

static void PrintFitted(u32 x, u32 y, u32 width, const u8 *text)
{
    u32 font = GetFontIdToFit(text, FONT_NORMAL, 0, width);
    AddTextPrinterParameterized(UI.window, font, text, x, y, TEXT_SKIP_DRAW, NULL);
}

static const u8 *MoveEffectText(enum Move move)
{
    switch (move)
    {
    case MOVE_THIEF: case MOVE_COVET:
        return T("Deals damage without stealing\nthe foe's item.");
    case MOVE_TRICK:
        return RunIsHoenn() ? T("Fails in Hoenn Run. Held items\ncannot be swapped.")
             : RunIsJohto() ? T("Fails in Johto Run. Held items\ncannot be swapped.")
                            : T("Fails in Kanto Run. Held items\ncannot be swapped.");
    default:
        return GetMoveDescription(move);
    }
}

static void DrawMoveDetails(struct Pokemon *mon, enum Move move)
{
    enum Type type = GetMoveType(move);
    u32 power = move == MOVE_RETURN || move == MOVE_FRUSTRATION
        ? RunFriendshipPower(mon, move) : GetMovePower(move);
    u32 accuracy = GetMoveAccuracy(move);
    bool32 status = GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS;

    bool32 payday = move == MOVE_PAY_DAY && GetMonAbility(mon) == ABILITY_PAYDAY;
    if (payday)
        power *= 3;
    if (move == MOVE_SECRET_POWER && GetMonAbility(mon) == ABILITY_SECRET_KEEPER)
        power = 100;
    if (move == MOVE_HIDDEN_POWER)
    {
        type = GetDynamicMoveType(mon, move, 0, ABILITY_NONE, HOLD_EFFECT_NONE, MON_OUTSIDE_BATTLE);
        // Gen 3 uses the second bit of each IV in HP, Atk, Def, Spe, SpA, SpD order.
        u32 bits = 0;
        for (u32 i = 0; i < NUM_STATS; i++)
            bits |= ((GetMonData(mon, MON_DATA_HP_IV + i) >> 1) & 1) << i;
        power = 30 + 40 * bits / 63;
    }

    Print(148, 21, gTypesInfo[type].name);
    if (status)
        Print(148, 37, T("Status"));
    else
        Print(148, 37, gTypesInfo[type].damageCategory == DAMAGE_CATEGORY_PHYSICAL ? T("Physical") : T("Special"));
    Print(148, 53, T("{COLOR BLUE}Power"));
    if (power > 1)
        Number(197, 53, power);
    else
        Print(197, 53, T("---"));
    Print(148, 69, T("{COLOR BLUE}Acc."));
    if (accuracy)
        Number(197, 69, accuracy);
    else
        Print(197, 69, T("---"));
    Print(148, 85, T("{COLOR BLUE}PP"));
    Number(197, 85, GetMovePP(move));
    // Keep the move list, category and power visible when comparing stats.
    if (UI.stats)
    {
        DrawMonStats(mon, 105);
        return;
    }
    // A single percentage would be misleading for moves with independent rolls.
    u32 chance = GetMoveAdditionalEffectCount(move) == 1 ? GetMoveAdditionalEffectById(move, 0)->chance : 0;
    if (chance > 0 && chance < 100)
    {
        u8 percent[5];
        ConvertIntToDecimalStringN(percent, chance, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringAppend(percent, T("%"));
        Print(179, 105, T("{COLOR BLUE}Effect"));
        Print(179, 121, percent);
        PrintFitted(4, 105, 171, MoveEffectText(move));
    }
    else
        PrintFitted(4, 105, 216, payday ? T("Payday adds 45% prize money\nonce per battle.") : MoveEffectText(move));
}

static void DrawLearn(void)
{
    struct Pokemon *mon = &TEAM[UI.slot];
    // Cursor zero previews the incoming move. Only rows 1-4 map to party moves.
    enum Move move = UI.cursor ? GetMonData(mon, MON_DATA_MOVE1 + UI.cursor - 1) : UI.newMove;
    PrintFitted(4, 0, 70, PartnerName(mon));
    bool32 locked = UI.cursor && RunLockedMove(GetMonData(mon, MON_DATA_SPECIES), move);
    PrintFitted(78, 0, 58, locked ? T("{COLOR RED}Locked") : UI.cursor ? T("{COLOR BLUE}A Replace") : T("{COLOR BLUE}A Compare"));
    Print(141, 0, UI.stats || RUN.phase == RUN_TUTOR ? T("B Back") : T("B Skip"));
    Print(182, 0, UI.stats ? T("{COLOR BLUE}R Info") : T("{COLOR BLUE}R Stats"));
    for (u32 i = 0; i <= MAX_MON_MOVES; i++)
    {
        u32 y = 21 + 16 * i;
        u32 id = i ? GetMonData(mon, MON_DATA_MOVE1 + i - 1) : UI.newMove;
        if (UI.cursor == UI.count++)
            Print(3, y, T("{COLOR RED}{RIGHT_ARROW}"));
        PrintFitted(16, y, i ? 118 : 91, GetMoveName(id));
    }
    Print(110, 21, T("{COLOR BLUE}NEW"));

    DrawMoveDetails(mon, move);
}

#define TUTOR_ROWS 5

static void DrawTutorList(void)
{
    static const u8 sources[][10] = {_("Level"), _("Egg"), _("Tutor"), _("Special")};
    struct Pokemon *mon = &TEAM[UI.slot];
    UI.count = UI.tutor.count;
    u32 first = UI.cursor / TUTOR_ROWS * TUTOR_ROWS;
    PrintFitted(4, 0, 69, PartnerName(mon));
    Number(77, 0, UI.cursor + 1);
    Print(94, 0, T("/"));
    Number(102, 0, UI.count);
    Print(125, 0, sources[UI.tutor.sources[UI.cursor]]);
    Print(175, 0, UI.stats ? T("R Info") : T("R Stats"));
    for (u32 i = first; i < first + TUTOR_ROWS && i < UI.count; i++)
    {
        u32 y = 21 + 16 * (i - first);
        if (i == UI.cursor)
            Print(3, y, T("{COLOR RED}{RIGHT_ARROW}"));
        PrintFitted(16, y, 123, GetMoveName(UI.tutor.moves[i]));
    }
    DrawMoveDetails(mon, UI.tutor.moves[UI.cursor]);
}

static void BackToTutor(void)
{
    Go(TUTOR_LIST);
    UI.cursor = UI.tutorCursor;
}

bool32 RunTeachMove(u32 slot, u32 move, u32 moveSlot)
{
    if (RUN.phase != RUN_TUTOR || slot >= TEAM_SIZE || moveSlot >= MAX_MON_MOVES)
        return FALSE;
    struct Pokemon *mon = &TEAM[slot];
    struct RunTutorList available;
    RunTutorMoves(mon, &available);
    for (u32 i = 0; i < available.count; i++)
    {
        if (available.moves[i] != move)
            continue;
        if (RunLockedMove(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_MOVE1 + moveSlot)))
            return FALSE;
        RemoveMonPPBonus(mon, moveSlot);
        SetMonMoveSlot(mon, move, moveSlot);
        RUN.phase = RUN_TUTORED;
        return TRUE;
    }
    return FALSE;
}

static void TeachSelectedMove(u32 moveSlot)
{
    if (RunTeachMove(UI.slot, UI.newMove, moveSlot))
        Go(SAVE_TUTOR);
    else
        BackToTutor();
}

static void FinishLearning(void)
{
    Close();
    Go(LEVELS);
}

static void BackToMoves(void)
{
    Go(LEARN);
    UI.cursor = UI.pick + 1;
}

static bool32 HasActiveRun(void)
{
    return RunCanContinue() && RUN.phase != RUN_WON && RUN.phase != RUN_LOST;
}

static void DrawRegions(void)
{
    const u32 rows = 4;
    bool32 active = HasActiveRun();
    u32 count = ARRAY_COUNT(sRegions) + active;
    u32 first = UI.cursor / rows * rows;
    Print(4, 0, T("{COLOR BLUE}Choose a region"));
    if (count > rows)
    {
        Number(169, 0, UI.cursor + 1);
        Print(187, 0, T("/"));
        Number(198, 0, count);
    }
    if (active)
    {
        Print(4, 18, T("Active run"));
        PrintFitted(68, 18, 78, sRegions[RUN.region].name);
        Print(150, 18, T("Battle"));
        Number(193, 18, RUN.floor);
    }
    else
        Print(4, 18, T("No active run"));

    UI.count = first;
    for (u32 i = first; i < count && i < first + rows; i++)
    {
        u32 y = 40 + (i - first) * 19;
        if (i == ARRAY_COUNT(sRegions))
            Row(y, T("{COLOR RED}Retire run"));
        else
        {
            Row(y, sRegions[i].name);
            if (!RunRegionEnabled(i))
                Print(115, y, T("Coming soon"));
            else
            {
                u8 wins[9];
                if (active && i == RUN.region)
                    Print(72, y, T("{COLOR BLUE}Continue"));
                Print(134, y, T("Wins"));
                ConvertIntToDecimalStringN(wins, RunRegionWins(i), STR_CONV_MODE_LEFT_ALIGN, 8);
                Print(GetStringRightAlignXOffset(FONT_NORMAL, wins, 212), y, wins);
            }
        }
    }
    UI.count = count;
    Print(4, 122, active ? T("A: Select    B: Resume run") : T("A: Start a new run    B: Title"));
}

static void DrawRegionConfirmation(void)
{
    bool32 retire = UI.returnCursor == ARRAY_COUNT(sRegions);
    Print(4, 4, retire ? T("{COLOR RED}Retire your run?") : T("{COLOR RED}Overwrite your run?"));
    StringCopy(gStringVar1, T("Your "));
    StringAppend(gStringVar1, sRegions[RUN.region].name);
    StringAppend(gStringVar1, T(" run will end."));
    PrintFitted(4, 30, 214, gStringVar1);
    Print(4, 49, T("All progress will be lost."));
    Row(87, T("Keep my run"));
    if (retire)
        Row(110, T("Retire run"));
    else
    {
        StringCopy(gStringVar1, T("Start a new run in "));
        StringAppend(gStringVar1, sRegions[UI.returnCursor].name);
        Row(110, gStringVar1);
    }
}

static u32 LeaderScene(u32 species)
{
    switch (species)
    {
    case SPECIES_STARMIE: return MISTY;
    case SPECIES_RAICHU: return SURGE;
    case SPECIES_BELLOSSOM: return ERIKA;
    case SPECIES_VENOMOTH: return SCENE_JANINE;
    case SPECIES_ALAKAZAM: return SABRINA;
    case SPECIES_MAGMAR: return BLAINE;
    case SPECIES_PIDGEOT: return SCENE_BLUE_GYM;
    default: return BROCK;
    }
}

static void DrawPrep(u32 boss, u32 bossBattle)
{
    bool32 next = RUN.floor == bossBattle;
    u8 line[80];
    u8 *end = StringCopy(line, T("Battle "));
    end = ConvertIntToDecimalStringN(end, RUN.floor, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(end, T(" / 30"));
    Print(3, 0, sRegions[RUN.region].heading);
    Print(53, 0, line);
    Money(138, 0, GetMoney(&gSaveBlock1Ptr->money));

    if (next)
        end = StringCopy(line, T("{COLOR RED}BOSS NEXT!  "));
    else
    {
        end = StringCopy(line, T("{COLOR BLUE}Boss at battle "));
        end = ConvertIntToDecimalStringN(end, bossBattle, STR_CONV_MODE_LEFT_ALIGN, 2);
        end = StringCopy(end, T(":  "));
    }
    StringCopy(end, boss == PROF_OAK ? T("Professor Oak") : gRunOpponents[boss].name);
    PrintFitted(3, 19, 158, line);
    PrintFitted(15, 43, 70, RUN.phase == RUN_REWARD ? T("Choose reward")
                : RunHoennDoubleNext() ? T("Double battle") : next ? T("Face boss") : T("Face trainer"));
    Print(99, 43, T("Party"));
    Print(15, 62, T("Bag"));
    Print(99, 62, T("Main Menu"));
    Print(3 + 84 * (UI.cursor % 2), 43 + 19 * (UI.cursor / 2), T("{COLOR RED}{RIGHT_ARROW}"));
    UI.count = 4;

    u32 leader = boss == JG_LEADERS ? RunJohtoLeaderAt(RUN.seed, UI.previewIndex) : SPECIES_NONE;
    FramePrep();
    ShowScene(leader ? LeaderScene(leader) : boss);
    u32 pic = leader ? RunLeaderPortrait(leader) : RunPortrait(boss, gRunOpponents[boss].trainer);
    if (RunBossPartnerPortrait(boss) && UI.previewIndex % 2)
        pic = RunBossPartnerPortrait(boss);
    UI.pic = CreateTrainerPicSprite(pic, TRUE, 200, 118, 15, TAG_NONE);
    if (UI.pic < MAX_SPRITES)
        gSprites[UI.pic].oam.priority = 0;
}

static void Draw(void)
{
    // Keep the regional opening visible above the dialogue.
    bool32 opening = (UI.screen == INTRO || UI.screen == DRAFT_SAVE) && (RunIsJohto() || RunIsHoenn());
    u32 height = UI.screen == PREP ? 10 : opening ? 7 : 18;
    RemovePic();
    if (UI.window != WINDOW_NONE && GetWindowAttribute(UI.window, WINDOW_HEIGHT) != height)
        // The replacement window commits the whole tilemap. Avoid a DMA
        // from freed window memory while the next panel is being drawn.
        CloseWindow(FALSE);
    if (UI.window == WINDOW_NONE)
    {
        struct WindowTemplate wt = CreateWindowTemplate(0, 1, 19 - height, 28, height, 15, 1);
        UI.window = AddWindow(&wt);
        SetStandardWindowBorderStyle(UI.window, FALSE);
    }
    FillWindowPixelBuffer(UI.window, PIXEL_FILL(1));
    UI.dirty = FALSE;
    UI.count = 0;
    switch (UI.screen)
    {
    case DRAFT_SAVE: case SAVE_FIGHT: case SAVE_WIN: case SAVE_CHOICE: case SAVE_TUTOR:
    case SAVE_MENU: case SAVE_RETIRE:
    case SAVE_RECRUIT: case SAVE_PREP: case SAVE_ITEM: case FINISH:
        if (opening)
        {
            Print(4, 0, RunIsHoenn() ? T("{COLOR BLUE}PROF. BIRCH'S LAB") : T("{COLOR BLUE}PROF. ELM'S LAB"));
            Print(4, 18, T("Saving your run..."));
            Print(4, 36, T("Please don't turn off the power."));
            break;
        }
        Print(4, 42, T("{COLOR BLUE}Saving your run..."));
        Print(4, 66, T("Please don't turn off the power."));
        break;
    case TYROGUE_CHOICE:
        Print(4, 8, T("What should Tyrogue become?"));
        Row(36, T("Hitmonlee"));
        Row(60, T("Hitmonchan"));
        Row(84, T("Hitmontop"));
        Row(108, T("Keep Tyrogue"));
        break;
    case INTRO:
        if (opening)
        {
            Print(4, 0, sRegions[RUN.region].intro);
            Print(4, 18, T("Win all 30 battles in this roguelike!"));
            Row(36, T("Choose your team"));
            break;
        }
        Print(4, 8, T("{COLOR BLUE}And so, your adventure begins!"));
        Print(4, 40, T("In this roguelike, you must win"));
        Print(4, 60, T("all 30 battles across the"));
        Print(4, 80, sRegions[RUN.region].intro);
        Row(120, T("Choose your team"));
        break;
    case OVERWRITE:
        Print(4, 8, T("Replace the existing save?"));
        Row(48, T("No, return to title"));
        Row(72, T("Yes, start a new game"));
        break;
    case PICK: DrawDraft(); break;
    case ACCEPT: case DISCARD:
        Print(4, 8, UI.screen == ACCEPT ? T("Add to your team?") : T("Permanently release?"));
        Print(4, 36, PartnerName(UI.screen == ACCEPT ? &gRunOffers[UI.pick] : &TEAM[UI.replace]));
        if (UI.screen == DISCARD)
        {
            u32 held = GetMonData(&TEAM[UI.replace], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE)
            {
                Print(4, 54, T("{COLOR BLUE}Back to Bag"));
                PrintFitted(92, 54, 126, GetItemName(held));
            }
        }
        Row(76, UI.screen == ACCEPT ? T("Choose") : T("Go back"));
        Row(98, UI.screen == ACCEPT ? T("Choose + nickname") : T("Release and replace"));
        if (UI.screen == ACCEPT)
            Row(120, T("Go back"));
        break;
    case TUTOR_DONE:
        Print(4, 8, T("{COLOR BLUE}Lesson complete!"));
        if (UI.newMove != MOVE_NONE)
        {
            Print(4, 36, PartnerName(&TEAM[UI.slot]));
            Print(4, 55, T("learned"));
            PrintFitted(54, 55, 160, GetMoveName(UI.newMove));
        }
        else
            Print(4, 36, T("Your lesson has been saved."));
        Row(104, T("Return to battle prep"));
        break;
    case TUTOR_EMPTY:
        Print(4, 12, T("No new moves available."));
        Row(72, T("Choose another Pokémon"));
        break;
    case TUTOR_LIST: DrawTutorList(); break;
    case TUTOR_CONFIRM:
        Print(4, 4, T("{COLOR BLUE}Teach this move?"));
        Print(16, 28, PartnerName(&TEAM[UI.slot]));
        Print(16, 47, GetMoveName(UI.newMove));
        Print(4, 70, T("One move per visit."));
        Row(98, T("Teach move"));
        Row(118, T("Go back"));
        break;
    case TUTOR_PARTY: case REPLACE:
        Print(4, 0, UI.screen == TUTOR_PARTY ? T("{COLOR BLUE}Move Tutor    {COLOR DARK_GRAY}1 lesson    B Leave") : T("Choose a partner to release"));
        for (u32 i = 0; i < TEAM_SIZE; i++)
            PartyRow(i);
        break;
    case LEARN: DrawLearn(); break;
    case CONFIRM_SKIP:
        if (UI.returnScreen == TUTOR_PARTY)
        {
            Print(4, 8, T("{COLOR BLUE}Leave without a lesson?"));
            Print(4, 32, T("You will lose this lesson."));
            Row(82, T("Go back"));
            Row(104, T("Save and leave"));
        }
        else if (UI.returnScreen == LEARN)
        {
            Print(4, 8, T("{COLOR BLUE}Skip learning this move?"));
            Print(16, 32, GetMoveName(UI.newMove));
            Row(82, T("Go back"));
            Row(104, T("Skip move"));
        }
        else
        {
            bool32 mart = UI.returnScreen == MART;
            Print(4, 8, mart ? T("{COLOR BLUE}Leave the Poké Mart?") : T("{COLOR BLUE}Leave without recruiting?"));
            Print(4, 32, mart ? T("This will end your visit.") : T("These offers will be lost."));
            Row(82, T("Go back"));
            Row(104, mart ? T("Leave the Mart") : T("Keep current team"));
        }
        break;
    case CONFIRM_MOVE:
        Print(4, 0, T("{COLOR BLUE}Forget this move?"));
        Print(16, 19, GetMoveName(GetMonData(&TEAM[UI.slot], MON_DATA_MOVE1 + UI.pick)));
        Print(4, 42, T("{COLOR BLUE}Learn instead"));
        Print(16, 61, GetMoveName(UI.newMove));
        Row(98, T("Replace move"));
        Row(118, T("Go back"));
        break;
    case REPORT:
    {
        static const u8 stats[][5] = {_("HP"), _("Atk"), _("Def"), _("Spe"), _("SpA"), _("SpD")};
        const struct RunRewards *r = &UI.rewards;
        Row(120, T("Continue"));
        Print(126, 120, UI.stats ? T("R  Rewards") : T("R  Party EXP"));
        if (UI.stats)
        {
            Print(4, 0, T("{COLOR BLUE}EXP gained"));
            for (u32 i = 0; i < TEAM_SIZE; i++)
            {
                u32 y = 18 + 16 * i;
                Print(4, y, PartnerName(&TEAM[i]));
                Number(100, y, UI.earned[i]);
                if (!UI.earned[i] && (GetMonData(&TEAM[i], MON_DATA_IS_EGG)
                    || (RUN.floor == RUN_STAGE_SIZE + 1 && GetMonData(&TEAM[i], MON_DATA_SPECIES) == SPECIES_TOGEPI_OMELETTE)))
                    Print(155, y, T("Egg"));
                else if (UI.earned[i] < RunSlotXp(r, UI.bonuses, i))
                    Print(155, y, T("Lv. 100"));
                else if (UI.bonuses.luckyEggMask & (1u << i))
                    Print(155, y, T("{COLOR BLUE}Lucky Egg"));
            }
            break;
        }
        const u8 *milestone = MilestoneText(RUN.floor - 1);
        if (milestone != NULL)
            Print(4, 0, milestone);
        else
            Print(4, 0, T("{COLOR BLUE}Victory!  Team restored."));
        u32 spacing = UI.delivery && UI.pickup ? 15 : 17;
        u32 y = spacing;
        DrawRewardLine(y, T("Party EXP"), r->baseXp, r->xpPercent, r->xp, FALSE);
        for (u32 i = 0; i < TEAM_SIZE; i++)
        {
            if (UI.bonuses.luckyEggMask & (1u << i))
            {
                y += spacing;
                DrawRewardLine(y, T("Egg EXP"), r->baseXp, r->xpPercent + LUCKY_EGG_PERCENT, RunSlotXp(r, UI.bonuses, i), FALSE);
                break;
            }
        }
        y += spacing;
        DrawRewardLine(y, T("Money"), r->baseMoney, r->moneyPercent, r->money, TRUE);
        y += spacing;
        Print(4, y, T("EV bank"));
        Print(66, y, stats[r->stat]);
        Print(111, y, T("+"));
        Number(119, y, r->evGain);
        if (UI.bonuses.machoBraces)
        {
            Print(144, y, T("Brace x"));
            Number(190, y, UI.bonuses.machoBraces);
        }
        if (UI.prize)
        {
            y += spacing;
            Print(4, y, GetItemName(UI.prize));
            if (GetItemPocket(UI.prize) == POCKET_TM_HM)
                Print(64, y, GetMoveName(GetItemTMHMMoveId(UI.prize)));
        }
        if (UI.delivery)
        {
            y += spacing;
            Print(4, y, RunIsHoenn() ? T("{COLOR BLUE}Found") : T("{COLOR BLUE}Santa"));
            Print(66, y, GetItemName(UI.delivery));
        }
        if (UI.pickup)
        {
            Print(4, y + spacing, T("{COLOR BLUE}Pickup"));
            Print(66, y + spacing, GetItemName(UI.pickup));
        }
        break;
    }
    case REWARD:
        Print(4, 0, T("{COLOR BLUE}Choose a reward"));
        Money(148, 0, GetMoney(&gSaveBlock1Ptr->money));
        Print(4, 18, T("Your choice will be saved."));
        Print(4, 37, T("Boss"));
        Print(44, 37, gRunOpponents[RunBoss(RUN.floor)].name);
        Row(60, T("Choose an item"));
        Row(80, T("Move Tutor"));
        Row(100, T("Visit Poké Mart"));
        Row(120, T("Back to party and bag (B)"));
        break;
    case ITEM_PICK:
        Print(4, 0, T("{COLOR BLUE}Choose an item + a free Berry!"));
        for (u32 i = 0; i < 3; i++)
            Row(23 + 19 * i, GetItemName(gRunItems[i]));
        Print(4, 85, T("{COLOR BLUE}Held effect"));
        Print(4, 103, ItemEffect(gRunItems[UI.cursor]));
        break;
    case RETURNED_ITEM:
        Print(4, 12, T("{COLOR BLUE}Returned to your Bag"));
        Print(16, 38, GetItemName(UI.returnedItem));
        Print(4, 66, T("Now in Bag"));
        Number(88, 66, CountTotalItemQuantityInBag(UI.returnedItem));
        Row(108, T("Continue"));
        break;
    case ITEM_RECEIPT:
        Print(4, 6, T("{COLOR BLUE}You received"));
        Print(16, 26, GetItemName(gRunItems[UI.pick]));
        Print(4, 54, T("{COLOR BLUE}Bonus Berry!"));
        Print(16, 74, GetItemName(gRunBerry));
        Row(116, T("Continue"));
        break;
    case MART:
        Print(4, 4, T("{COLOR BLUE}Poké Mart"));
        Row(36, T("Supplies and evolution"));
        Row(60, T("Technical Machines"));
        Row(84, T("Leave the Mart"));
        break;
    case OAK_INTRO:
        Print(4, 0, T("{COLOR BLUE}Professor Oak"));
        Print(4, 22, T("Ah, there you are!"));
        Print(4, 40, T("Remember the Pokémon"));
        Print(4, 58, T("you left at my lab?"));
        Print(4, 76, T("My, how they've grown!"));
        Print(4, 94, T("See for yourself!"));
        UI.pic = CreateTrainerPicSprite(RunPortrait(PROF_OAK, gRunOpponents[PROF_OAK].trainer), TRUE, 186, 78, 15, TAG_NONE);
        if (UI.pic < MAX_SPRITES)
            gSprites[UI.pic].oam.priority = 0;
        Row(120, T("Battle Professor Oak"));
        break;
    case PREP: case CONFIRM:
    {
        u32 boss = RunBoss(RUN.floor);
        u32 bossBattle = RUN.floor >= RUN_GAUNTLET ? RUN.floor : ((RUN.floor + 2) / RUN_STAGE_SIZE) * RUN_STAGE_SIZE;
        if (UI.screen == PREP)
        {
            DrawPrep(boss, bossBattle);
            break;
        }
        bool32 bossNext = RUN.floor == bossBattle;
        u8 line[48];
        Print(4, 0, sRegions[RUN.region].heading);
        Print(74, 0, RunHoennDoubleNext() ? T("Double battle") : T("Next battle"));
        ConvertIntToDecimalStringN(line, RUN.floor, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(line, T(" / 30"));
        Print(145, 0, line);
        if (bossNext)
            Print(4, 20, T("{COLOR RED}BOSS BATTLE NEXT!"));
        else
        {
            u8 *end = StringCopy(line, T("{COLOR BLUE}Upcoming boss at battle "));
            ConvertIntToDecimalStringN(end, bossBattle, STR_CONV_MODE_LEFT_ALIGN, 3);
            Print(4, 20, line);
        }
        Print(4, 38, boss == PROF_OAK ? T("Professor Oak") : gRunOpponents[boss].name);
        if (RunBossPartnerPortrait(boss))
        {
            UI.pic = CreateTrainerPicSprite(gRunOpponents[boss].trainer, TRUE, 162, 79, 15, TAG_NONE);
            UI.secondPic = CreateTrainerPicSprite(RunBossPartnerPortrait(boss), TRUE, 203, 111, 14, TAG_NONE);
            if (UI.secondPic < MAX_SPRITES)
                gSprites[UI.secondPic].oam.priority = 0;
        }
        else
        {
            u32 pic = boss == JG_LEADERS ? RunLeaderPortrait(RunJohtoLeaderAt(RUN.seed, UI.previewIndex))
                                          : RunPortrait(boss, gRunOpponents[boss].trainer);
            UI.pic = CreateTrainerPicSprite(pic, TRUE, 187, 95, 15, TAG_NONE);
        }
        if (UI.pic < MAX_SPRITES)
            gSprites[UI.pic].oam.priority = 0;
        Print(4, 58, T("Money"));
        Money(52, 58, GetMoney(&gSaveBlock1Ptr->money));
        Row(88, RunHoennDoubleNext() ? T("Save and fight duo")
                : bossNext ? T("Save and fight boss") : T("Save and battle"));
        Row(110, T("Go back"));
        break;
    }
    case DUPE_NOTICE:
        Print(4, 12, T("{COLOR BLUE}Item Dupe!"));
        Print(4, 40, T("MISSINGNO. put a copy of"));
        PrintFitted(4, 59, 210, GetItemName(UI.duplicated));
        Print(4, 78, T("in your Bag!"));
        Row(114, T("Continue"));
        break;
    case RESULT:
        if (RUN.phase == RUN_WON)
        {
            Print(4, 2, T("{COLOR BLUE}Congratulations, Champion!"));
            Print(4, 24, T("And so, with 30 victories,"));
            if (RunIsHoenn())
            {
                Print(4, 41, T("our heroes conquer Hoenn!"));
                Print(4, 61, T("Even up on Sky Pillar,"));
                Print(4, 78, T("this team was a cut above!"));
            }
            else if (RunIsJohto())
            {
                Print(4, 41, T("our heroes conquer Johto!"));
                Print(4, 61, T("Even Red had to admit..."));
                Print(4, 78, T("that team was red-hot!"));
            }
            else
            {
                Print(4, 41, T("our heroes conquer Kanto!"));
                Print(4, 61, T("Mewtwo may be Psychic,"));
                Print(4, 78, T("but it never saw THAT coming!"));
            }
            Print(4, 99, T("{COLOR BLUE}You received the Master Ball!"));
            Row(122, T("Continue"));
        }
        else
        {
            Print(4, 6, T("Your team has fainted."));
            Print(4, 32, T("Battles won"));
            Number(105, 32, RUN.floor - 1);
            Row(110, T("Continue"));
        }
        break;
    case REGION: DrawRegions(); break;
    case CONFIRM_REGION: DrawRegionConfirmation(); break;
    case SAVE_ERROR:
        Print(4, 12, T("Could not save your run."));
        Row(68, T("Retry"));
        break;
    case FULL_BAG:
        if (RUN.phase == RUN_RECRUIT || RUN.phase == RUN_WILD_RECRUIT)
        {
            Print(4, 12, T("No room for the held item."));
            Print(4, 36, T("Your team is unchanged."));
        }
        else
            Print(4, 12, T("No room for this item."));
        Row(68, T("Go back"));
        break;
    case INVALID:
        Print(4, 12, T("Incompatible save. Start anew."));
        Row(68, T("Return to title"));
        break;
    }
    PutWindowTilemap(UI.window);
    CopyWindowToVram(UI.window, COPYWIN_FULL);
}

bool32 RunReplacePartner(u32 slot, const struct Pokemon *recruit)
{
    // The party and bag must change together before the same checkpoint.
    u32 held = GetMonData(&TEAM[slot], MON_DATA_HELD_ITEM);
    if (held != ITEM_NONE && !AddBagItem(held, 1))
        return FALSE;

    TEAM[slot] = *recruit;
    u8 wins = 0;
    SetMonData(&TEAM[slot], MON_DATA_RUN_BOSS_WINS, &wins);
    UI.returnedItem = held;
    return TRUE;
}

static void FinishRecruitment(void)
{
    if (RUN.phase == RUN_DRAFT)
    {
        if (++RUN.draft < 3)
            Lab(DRAFT_SAVE);
        else
            Go(SAVE_FIGHT);
    }
    else
        Stage(SAVE_RECRUIT);
}

static void StartNickname(void)
{
    struct Pokemon *mon = &TEAM[UI.slot];
    UI.nickname[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_NICKNAME, UI.nickname, GetMonData(mon, MON_DATA_SPECIES),
                   GetMonGender(mon), GetMonData(mon, MON_DATA_PERSONALITY), CB2_ReturnToFieldFadeFromBlack);
}

static void TakeOffer(void)
{
    struct Pokemon *mon = &gRunOffers[UI.pick];
    UI.slot = TEAM_SIZE == PARTY_SIZE ? UI.replace : TEAM_SIZE;
    if (TEAM_SIZE == PARTY_SIZE)
    {
        if (!RunReplacePartner(UI.replace, mon))
        {
            Go(FULL_BAG);
            return;
        }
    }
    else
    {
        TEAM[TEAM_SIZE] = *mon;
        u8 wins = 0;
        SetMonData(&TEAM[TEAM_SIZE], MON_DATA_RUN_BOSS_WINS, &wins);
        CalculatePlayerPartyCount();
    }
    RunRecordDeclined(UI.pick);
    if (UI.giveNickname)
    {
        Go(NAME_DONE);
        Open(StartNickname);
    }
    else
        FinishRecruitment();
}

static void ChooseReward(u32 row)
{
    static const u8 choices[] = {RUN_ITEM, RUN_TUTOR, RUN_MART};
    if (row >= ARRAY_COUNT(choices))
    {
        Go(PREP);
        return;
    }
    if (choices[row] == RUN_ITEM)
    {
        RunGenerateOffers();
        u32 i = 0;
        while (i < ARRAY_COUNT(gRunItems) && !CheckBagHasSpace(gRunItems[i], 1))
            i++;
        if (i == ARRAY_COUNT(gRunItems) || !CheckBagHasSpace(gRunBerry, 1))
        {
            Go(FULL_BAG);
            return;
        }
    }
    RUN.phase = choices[row];
    Go(SAVE_CHOICE);
}

static void OpenChoice(void)
{
    // Save the checkpoint before any warp or offer is shown.
    switch (RUN.phase)
    {
    case RUN_RECRUIT: case RUN_WILD_RECRUIT:
        RunGenerateOffers();
        Lab(PICK);
        break;
    case RUN_ITEM:
        RunGenerateOffers();
        Go(ITEM_PICK);
        break;
    case RUN_TUTOR: Warp(MAP_FUCHSIA_CITY_HOUSE3, 5, 4, TUTOR_PARTY); break;
    case RUN_MART: Warp(MAP_CERULEAN_CITY_MART, 3, 5, MART); break;
    }
}

static void StartSelectedRegion(u32 region)
{
    Close();
    RunStartRegion(region);
    if (RunIsJohto())
        Warp(MAP_NEW_BARK_TOWN, 12, 11, INTRO);
    else
        Lab(INTRO);
}

static void SelectRow(u32 row)
{
    switch (UI.screen)
    {
    case OVERWRITE:
        if (!row) Open(CB2_InitMainMenu);
        else Go(REGION);
        break;
    case TYROGUE_CHOICE:
    {
        static const u16 paths[] = {SPECIES_HITMONLEE, SPECIES_HITMONCHAN, SPECIES_HITMONTOP};
        Go(UI.returnScreen);
        if (row < ARRAY_COUNT(paths))
        {
            Close();
            gCB2_AfterEvolution = CB2_ReturnToFieldFadeFromBlack;
            BeginEvolutionScene(&TEAM[UI.slot], paths[row], TRUE, UI.slot);
        }
        break;
    }
    case INTRO:
        if (RunIsJohto())
            Lab(DRAFT_SAVE);
        else
            Go(DRAFT_SAVE);
        break;
    case OAK_INTRO: Go(LAUNCH); break;
    case PICK:
        if (row == OfferCount()) ConfirmSkip();
        else
        {
            UI.pick = row;
            if (RunCurrentSpecial() == SPECIAL_OMELETTE)
            {
                UI.giveNickname = FALSE;
                if (TEAM_SIZE == PARTY_SIZE)
                    Go(REPLACE);
                else
                    TakeOffer();
                break;
            }
            Go(ACCEPT);
        }
        break;
    case ACCEPT:
        UI.giveNickname = row == 1;
        if (row == 2) Go(PICK);
        else if (TEAM_SIZE == PARTY_SIZE) Go(REPLACE);
        else TakeOffer();
        break;
    case REPLACE:
        UI.replace = row;
        Go(DISCARD);
        break;
    case DISCARD:
        if (!row) Go(PICK);
        else TakeOffer();
        break;
    case LEARN:
        if (row == 0)
        {
            UI.cursor = 1;
            UI.dirty = TRUE;
        }
        else
        {
            if (RunLockedMove(GetMonData(&TEAM[UI.slot], MON_DATA_SPECIES), GetMonData(&TEAM[UI.slot], MON_DATA_MOVE1 + row - 1)))
                return;
            UI.pick = row - 1;
            Go(CONFIRM_MOVE);
        }
        break;
    case CONFIRM_SKIP:
        if (!row)
            CancelSkip();
        else if (UI.returnScreen == LEARN)
            FinishLearning();
        else if (UI.returnScreen == PICK)
        {
            RunRecordDeclined(ARRAY_COUNT(gRunOffers));
            FinishRecruitment();
        }
        else
            Stage(SAVE_PREP);
        break;
    case CONFIRM_MOVE:
        if (row)
            BackToMoves();
        else if (RUN.phase == RUN_TUTOR)
            TeachSelectedMove(UI.pick);
        else
        {
            RemoveMonPPBonus(&TEAM[UI.slot], UI.pick);
            SetMonMoveSlot(&TEAM[UI.slot], UI.newMove, UI.pick);
            FinishLearning();
        }
        break;
    case REPORT:
        // The EXP bar sound loops until explicitly stopped, even after leaving.
        if (UI.reportSound == REPORT_EXP)
            m4aSongNumStop(SE_EXP);
        if (RUN.phase == RUN_WILD) Go(LAUNCH);
        else
        {
            // Pay advanced the floor without a map load. Let any fanfare finish.
            u16 music = RunSetupMusic();
            if (music != GetCurrentMapMusic())
                FadeOutAndPlayNewMapMusic(music, 4);
            Go(RUN.phase == RUN_RECRUIT || RUN.phase == RUN_WILD_RECRUIT ? OPEN_CHOICE : REWARD);
        }
        break;
    case REWARD: ChooseReward(row); break;
    case ITEM_PICK:
        if (!AddBagItem(gRunItems[row], 1))
            Go(FULL_BAG);
        else if (!AddBagItem(gRunBerry, 1))
        {
            RemoveBagItem(gRunItems[row], 1);
            Go(FULL_BAG);
        }
        else
        {
            UI.pick = row;
            Go(SAVE_ITEM);
        }
        break;
    case RETURNED_ITEM:
        UI.returnedItem = ITEM_NONE;
        Go(RUN.phase == RUN_REWARD ? REWARD : PREP);
        break;
    case ITEM_RECEIPT:
        Go(PREP);
        break;
    case TUTOR_DONE: Stage(SAVE_PREP); break;
    case TUTOR_PARTY:
        UI.slot = row;
        RunTutorMoves(&TEAM[row], &UI.tutor);
        Go(UI.tutor.count ? TUTOR_LIST : TUTOR_EMPTY);
        break;
    case TUTOR_EMPTY:
        Go(TUTOR_PARTY);
        UI.cursor = UI.slot;
        break;
    case TUTOR_LIST:
        UI.tutorCursor = row;
        UI.newMove = UI.tutor.moves[row];
        Go(GetMonData(&TEAM[UI.slot], MON_DATA_MOVE4) ? LEARN : TUTOR_CONFIRM);
        break;
    case TUTOR_CONFIRM:
        if (row) BackToTutor();
        else
        {
            u32 i = 0;
            while (i < MAX_MON_MOVES && GetMonData(&TEAM[UI.slot], MON_DATA_MOVE1 + i))
                i++;
            TeachSelectedMove(i);
        }
        break;
    case MART:
        if (row == 2) ConfirmSkip();
        else
        {
            Close();
            Go(SHOP);
            const u16 *stock = RunIsHoenn() ? sHoennStock : RunIsJohto() ? sJohtoStock : sStock;
            CreatePokemartMenu(row ? sMachines : stock);
        }
        break;
    case PREP:
        if (row == 0) Go(RUN.phase == RUN_REWARD ? REWARD : CONFIRM);
        else if (row == 3) Go(SAVE_MENU);
        else Open(row == 1 ? CB2_PartyMenuFromStartMenu : CB2_BagMenuFromStartMenu);
        break;
    case CONFIRM:
        if (row) Go(PREP);
        else Go(SAVE_FIGHT);
        break;
    case DUPE_NOTICE:
        UI.duplicated = ITEM_NONE;
        Go(RUN.phase == RUN_WILD_RECRUIT ? OPEN_CHOICE : REPORT);
        break;
    case RESULT: Go(REGION); break;
    case REGION:
        if (row != ARRAY_COUNT(sRegions) && !RunRegionEnabled(row))
            break;
        if (!HasActiveRun())
            StartSelectedRegion(row);
        else if (row == RUN.region)
            Go(PREP);
        else
        {
            UI.returnCursor = row;
            Go(CONFIRM_REGION);
        }
        break;
    case CONFIRM_REGION:
        if (!row)
        {
            Go(REGION);
            UI.cursor = UI.returnCursor;
        }
        else if (UI.returnCursor == ARRAY_COUNT(sRegions))
        {
            ClearRun();
            Go(SAVE_RETIRE);
        }
        else
            StartSelectedRegion(UI.returnCursor);
        break;
    case SAVE_ERROR: Go(UI.retry); break;
    case FULL_BAG:
        Go(RUN.phase == RUN_REWARD ? REWARD : RUN.phase == RUN_ITEM ? ITEM_PICK : PICK);
        break;
    case INVALID: Open(CB2_InitMainMenu); break;
    }
}

void RunField(void)
{
    if (gPaletteFade.active || ArePlayerFieldControlsLocked() || ScriptContext_IsEnabled())
        return;
    if (UI.next)
    {
        CloseWindow(FALSE);
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(UI.next);
        UI.next = NULL;
        UI.dirty = TRUE;
        return;
    }
    switch (UI.screen)
    {
    case NAME_DONE:
        if (UI.nickname[0] != EOS)
            SetMonData(&TEAM[UI.slot], MON_DATA_NICKNAME, UI.nickname);
        FinishRecruitment();
        return;
    case DRAFT_SAVE:
        if (Save())
        {
            RunGenerateOffers();
            Go(PICK);
        }
        return;
    case SAVE_TUTOR:
        if (Save()) Go(TUTOR_DONE);
        return;
    case SAVE_WIN:
        if (Save()) Go(UI.duplicated ? DUPE_NOTICE : REPORT);
        return;
    case SAVE_CHOICE:
        if (Save()) Go(UI.duplicated ? DUPE_NOTICE : OPEN_CHOICE);
        return;
    case OPEN_CHOICE:
        // A map change or battle launch resets the sound players.
        if ((RUN.phase == RUN_RECRUIT || RUN.phase == RUN_WILD_RECRUIT || RUN.phase == RUN_MART || RUN.phase == RUN_TUTOR) && IsSEPlaying())
            return;
        OpenChoice();
        return;
    case SAVE_RECRUIT: case SAVE_ITEM: case SAVE_PREP:
        RUN.phase = UI.screen == SAVE_RECRUIT ? RunNextPhase(RUN.floor, TRUE) : RUN_PREP;
        if (Save())
        {
            if (UI.returnedItem != ITEM_NONE)
                Go(RETURNED_ITEM);
            else
                Go(UI.screen == SAVE_ITEM ? ITEM_SAVED : RUN.phase == RUN_REWARD ? REWARD : PREP);
        }
        return;
    case ITEM_SAVED:
        if (!IsSEPlaying() && IsFanfareTaskInactive())
        {
            PlayFanfare(MUS_OBTAIN_ITEM);
            Go(ITEM_RECEIPT);
        }
        return;
    case SAVE_MENU: case SAVE_RETIRE:
        if (Save())
        {
            Go(REGION);
            UI.cursor = RUN.region;
        }
        return;
    case SAVE_FIGHT:
        RUN.phase = RUN_READY;
        if (Save()) Go(RUN.floor == RUN_GAUNTLET && !RunIsHoenn() ? OAK_INTRO : LAUNCH);
        return;
    case LAUNCH:
        if (IsSEPlaying()) return;
        Close();
        Go(BUSY);
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
        // Record the stage before battle. A Zubat that becomes Golbat during
        // the payout must wait until another boss victory to become Crobat.
        for (u32 i = 0; i < TEAM_SIZE; i++)
        {
            u32 species = GetMonData(&TEAM[i], MON_DATA_SPECIES);
            UI.pendingEvolution[i] = RUN.phase == RUN_WILD ? SPECIES_NONE
                : RunIsHoenn() ? RunHoennBossEvolution(species, RUN.floor) : RunJohtoBossEvolution(species, RUN.floor);
        }
        UI.bonuses = RunHeldBonuses();
        RunLaunch();
        return;
    case BUSY: case SHOP: return;
    case WILD_EVOLUTION:
        // A wild win gives no XP, but a level 20+ Nincada can still qualify.
        while (UI.slot < TEAM_SIZE)
        {
            u32 slot = UI.slot++;
            if (RunHoennShedinjaTarget(slot))
            {
                Close();
                gCB2_AfterEvolution = CB2_ReturnToFieldFadeFromBlack;
                BeginEvolutionScene(&TEAM[slot], SPECIES_SHEDINJA, TRUE, slot);
                return;
            }
        }
        HealPlayerParty();
        RUN.phase = RUN_WILD_RECRUIT;
        Go(SAVE_CHOICE);
        return;
    case SETTLE: StartLevels(); return;
    case LEVELS: Progress(); return;
    case PAY: Pay(); return;
    case FINISH:
        if (Save()) Go(RESULT);
        return;
    }
    if (UI.dirty)
    {
        Draw();
        return;
    }
    if (UI.screen == PREP)
    {
        u32 boss = RunBoss(RUN.floor);
        if ((boss == JG_LEADERS || RunBossPartnerPortrait(boss)) && ++UI.previewFrames == 90)
        {
            UI.previewFrames = 0;
            UI.previewIndex = (UI.previewIndex + 1) % (boss == JG_LEADERS ? PARTY_SIZE : 2);
            Draw();
        }
    }
    if (UI.screen == REPORT)
        UpdateReportSound();
    if ((UI.screen == REPORT || UI.screen == LEARN || UI.screen == TUTOR_LIST)
        && (JOY_NEW(R_BUTTON) || (UI.stats && JOY_NEW(B_BUTTON))))
    {
        UI.stats ^= 1;
        MenuSound(SE_DEX_PAGE);
        Draw();
    }
    else if (UI.screen == PICK && UI.cursor < OfferCount() && TEAM_SIZE && (JOY_NEW(L_BUTTON) || (UI.team && JOY_NEW(B_BUTTON))))
    {
        UI.team ^= 1;
        MenuSound(SE_DEX_PAGE);
        Draw();
    }
    else if (UI.screen == PICK && UI.cursor < OfferCount() && JOY_NEW(R_BUTTON))
    {
        UI.stats = UI.team || !UI.stats;
        UI.team = FALSE;
        MenuSound(SE_DEX_PAGE);
        Draw();
    }
    else if (UI.screen == TUTOR_LIST && JOY_REPEAT(DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT))
    {
        if (JOY_REPEAT(DPAD_LEFT))
            UI.cursor = UI.cursor >= TUTOR_ROWS ? UI.cursor - TUTOR_ROWS : 0;
        else if (JOY_REPEAT(DPAD_RIGHT))
            UI.cursor = min(UI.count - 1, UI.cursor + TUTOR_ROWS);
        else
            UI.cursor = (UI.cursor + (JOY_REPEAT(DPAD_UP) ? UI.count - 1 : 1)) % UI.count;
        MenuSound(SE_RG_BAG_CURSOR);
        Draw();
    }
    else if (UI.screen == PREP && JOY_NEW(DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT))
    {
        UI.cursor ^= JOY_NEW(DPAD_LEFT | DPAD_RIGHT) ? 1 : 2;
        MenuSound(SE_RG_BAG_CURSOR);
        Draw();
    }
    else if (UI.count > 1 && JOY_NEW(DPAD_UP | DPAD_DOWN))
    {
        UI.cursor = (UI.cursor + (JOY_NEW(DPAD_UP) ? UI.count - 1 : 1)) % UI.count;
        MenuSound(SE_RG_BAG_CURSOR);
        Draw();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        MenuSound(SE_SELECT);
        SelectRow(UI.cursor);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        switch (UI.screen)
        {
        case TYROGUE_CHOICE: Go(UI.returnScreen); break;
        case REGION:
            if (HasActiveRun()) Go(PREP);
            else Open(CB2_InitMainMenu);
            break;
        case CONFIRM_REGION: SelectRow(0); break;
        case PICK:
            if (RUN.phase == RUN_DRAFT) return;
            ConfirmSkip();
            break;
        case ACCEPT: case REPLACE: case DISCARD: Go(PICK); break;
        case CONFIRM: Go(PREP); break;
        case REWARD: Go(PREP); break;
        case PREP:
            if (RUN.phase != RUN_REWARD) return;
            Go(REWARD);
            break;
        case TUTOR_DONE: Stage(SAVE_PREP); break;
        case TUTOR_EMPTY: case TUTOR_LIST: Go(TUTOR_PARTY); UI.cursor = UI.slot; break;
        case TUTOR_CONFIRM: BackToTutor(); break;
        case LEARN:
            if (RUN.phase == RUN_TUTOR) BackToTutor();
            else ConfirmSkip();
            break;
        case TUTOR_PARTY: case MART: ConfirmSkip(); break;
        case CONFIRM_SKIP: CancelSkip(); break;
        case CONFIRM_MOVE: BackToMoves(); break;
        default: return;
        }
        MenuSound(SE_SELECT);
    }
}
