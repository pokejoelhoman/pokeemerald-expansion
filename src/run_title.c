#include "global.h"
#include "berry_fix_program.h"
#include "bg.h"
#include "clear_save_data_menu.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "palette.h"
#include "quickstart.h"
#include "reset_rtc_screen.h"
#include "run.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "task.h"
#include "title_screen.h"
#include "util.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// One 30x20 tile background. Repeated colors in the indexed image are
// intentional: paths and individual landmarks animate independently.
static const u32 sTiles[] = INCGFX_U32("graphics/title_screen/circuit.png", ".8bpp.smol");
static const u16 sColors[] = INCGFX_U16("graphics/title_screen/circuit.png", ".gbapal");

enum
{
    PATH_BASE = 64,     // 32 successive groups of edge, core and highlight
    LANDMARK_BASE = 160,
    LANDMARK_SIZE = 10, // marker, center, seven building colors, sparkle
    PROMPT = 250,
    DESTINATION = 252,
    CHEEK_SPARK = 255,
    LANDMARK_CAPACITY = (PROMPT - LANDMARK_BASE) / LANDMARK_SIZE,
};

// The first three banks depict the city, Bell Tower and Mt. Chimney.
// The snowy peak previews the next region. Add art in the corresponding
// palette bank when enabling a new region; no title-specific save fields.
_Static_assert((u32)RUN_REGION_COUNT <= LANDMARK_CAPACITY, "Extend title palette for more regions");

static EWRAM_DATA u8 sWins[LANDMARK_CAPACITY] = {0};

static void ReadTitleWins(void)
{
    bool32 saved = gSaveFileStatus == SAVE_STATUS_OK || gSaveFileStatus == SAVE_STATUS_ERROR;
    for (u32 i = 0; i < RUN_REGION_COUNT; i++)
    {
        u32 wins = saved ? RunRegionWins(i) : 0;
        sWins[i] = min(wins, 10);
    }
}

static void AnimateCircuit(u32 frame)
{
    // The head travels from Pikachu to the star. A cooler wake separates
    // consecutive pulses while keeping the underlying gold route visible.
    static const u16 pulse[][3] = {
        {RGB(21, 31, 31), RGB_WHITE, RGB_WHITE},
        {RGB(31, 31, 16), RGB_WHITE, RGB_WHITE},
        {RGB(31, 27,  4), RGB(31, 31, 21), RGB_WHITE},
        {RGB(23, 12,  4), RGB(31, 22,  5), RGB(31, 30, 12)},
        {RGB(11, 10, 11), RGB(25, 15,  3), RGB(31, 23,  6)},
        {RGB(19, 11,  6), RGB(29, 20,  5), RGB(31, 28, 15)},
        {RGB(29, 14,  3), RGB(31, 28,  7), RGB(31, 31, 24)},
    };
    u32 head = (frame / 3) & 31;
    for (u32 i = 0; i < 32; i++)
    {
        u32 tail = (head - i) & 31;
        const u16 *step = pulse[min(tail, ARRAY_COUNT(pulse) - 1)];
        for (u32 j = 0; j < 3; j++)
            gPlttBufferUnfaded[PATH_BASE + 3 * i + j] = step[j];
    }

    for (u32 i = 0; i < LANDMARK_CAPACITY; i++)
    {
        u32 base = LANDMARK_BASE + i * LANDMARK_SIZE;
        u32 beat = (frame + i * 32) & 127;
        u32 wins = sWins[i];
        bool32 enabled = RunRegionEnabled(i);
        u16 ocean = i < 2 ? RGB(2, 8, 17) : RGB(2, 6, 14);
        u16 *colors = &gPlttBufferUnfaded[base];

        colors[0] = !enabled ? RGB(6, 12, 17) : wins ? RGB(31, 23, 5) : RGB(6, 23, 28);
        colors[1] = enabled ? RGB_WHITE : RGB(10, 16, 20);
        for (u32 j = 2; j < LANDMARK_SIZE - 1; j++)
            colors[j] = enabled ? sColors[base + j] : RGB(2, 5, 11);
        colors[9] = wins >= 10 && beat < 18 ? RGB_WHITE : ocean;
        if (wins)
        {
            // Gold after one win, breathing light after five.
            u32 glow = wins < 5 ? 3 : 4 + (beat < 64 ? beat : 127 - beat) / 12;
            BlendPalette(base, 9, glow, RGB(31, 27, 7));
            CpuCopy16(&gPlttBufferFaded[base], colors, PLTT_SIZEOF(9));
        }
    }
    gPlttBufferUnfaded[PROMPT] = (frame & 63) < 48 ? RGB_WHITE : RGB(15, 19, 25);
    gPlttBufferUnfaded[DESTINATION] = head >= 24 ? RGB(31, 30, 12) : sColors[DESTINATION];
    gPlttBufferUnfaded[CHEEK_SPARK] = head < 4 ? RGB_WHITE : RGB(31, 25, 3);
    CpuCopy16(gPlttBufferUnfaded, gPlttBufferFaded, BG_PLTT_SIZE);
}

static void TitleVBlank(void)
{
    TransferPlttBuffer();
}

static void Task_CircuitTitle(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (data[0])
    {
    case 0:
        if (gPaletteFade.active)
            return;
        if (JOY_HELD(B_BUTTON | SELECT_BUTTON | DPAD_UP) == (B_BUTTON | SELECT_BUTTON | DPAD_UP))
            SetMainCallback2(CB2_InitClearSaveDataScreen);
        else if (JOY_HELD(B_BUTTON | SELECT_BUTTON | DPAD_LEFT) == (B_BUTTON | SELECT_BUTTON | DPAD_LEFT) && CanResetRTC())
        {
            m4aMPlayAllStop();
            SetMainCallback2(CB2_InitResetRtcScreen);
        }
        else if (JOY_HELD(B_BUTTON | SELECT_BUTTON) == (B_BUTTON | SELECT_BUTTON))
        {
            m4aMPlayAllStop();
            SetMainCallback2(CB2_InitBerryFixProgram);
        }
        else if (JOY_NEW(A_BUTTON | START_BUTTON))
        {
            PlayCry_Normal(SPECIES_PIKACHU, 0);
            data[0] = 1;
        }
        else if (QUICKSTART && JOY_NEW(SELECT_BUTTON))
            Quickstart();
        else if (data[1] >= 2700)
        {
            FadeOutMapMusic(10);
            BeginNormalPaletteFade(PALETTES_ALL, 3, 0, 16, RGB_BLACK);
            data[0] = 3;
        }
        else
            AnimateCircuit(++data[1]);
        break;
    case 1:
        AnimateCircuit(++data[1]);
        if (++data[2] >= 60)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITE);
            FadeOutBGM(4);
            data[0] = 2;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_InitMainMenu);
        break;
    case 3:
        if (!gPaletteFade.active && IsNotWaitingForBGMStop())
            SetMainCallback2(CB2_InitCopyrightScreenAfterTitleScreen);
        break;
    }
}

static void RunCircuitTitle(void)
{
    RunTasks();
    UpdatePaletteFade();
}

void CB2_InitCircuitTitle(void)
{
    SetVBlankCallback(NULL);
    StartTimer1();
    InitHeap(gHeap, HEAP_SIZE);
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetBgsAndClearDma3BusyFlags(FALSE);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_256COLOR | BGCNT_SCREENBASE(31));
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DecompressDataWithHeaderVram(sTiles, (void *)BG_CHAR_ADDR(0));
    volatile u16 *map = (volatile u16 *)BG_SCREEN_ADDR(31);
    for (u32 y = 0; y < DISPLAY_TILE_HEIGHT; y++)
        for (u32 x = 0; x < DISPLAY_TILE_WIDTH; x++)
            map[y * 32 + x] = y * (DISPLAY_TILE_WIDTH) + x;
    LoadPalette(sColors, 0, BG_PLTT_SIZE);
    ReadTitleWins();
    AnimateCircuit(0);
    BeginNormalPaletteFade(PALETTES_BG, 0, 16, 0, RGB_BLACK);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_BG0_ON);
    CreateTask(Task_CircuitTitle, 4);
    SetVBlankCallback(TitleVBlank);
    SetMainCallback2(RunCircuitTitle);
    m4aSongNumStart(MUS_TITLE);
}
