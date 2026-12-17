#include "global.h"
#include "gflib.h"
#include "task.h"
#include "main.h"
#include "menu.h"
#include "text.h"
#include "window.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "data.h"
#include "strings.h"
#include "event_data.h"
#include "script.h"
#include "new_menu_helpers.h"
#include "graphics.h"
#include "overworld.h"
#include "battle_main.h"
#include "constants/pokemon.h"
#include "constants/songs.h"

static const u8 sTextStatEditor[] = _("STAT EDITOR");
static const u8 sTextIVs[] = _("IV");
static const u8 sTextEVs[] = _("EV");
static const u8 sTextNature[] = _("NATURE");
static const u8 sTextAbility[] = _("ABILITY");
static const u8 sTextControls[] = _("UP/DOWN SELECT  L/R EDIT");


static void Task_StatEditor(u8 taskId);
static void StatEditor_Init(void);
static void StatEditor_Draw(void);
static void StatEditor_Exit(void);
static void VBlankCB_StatEditor(void);
static void CB2_StatEditor(void);

static u8 sStatEditorWindowId;
static u8 sStatEditorPartySlot;
static u8 sStatEditorCursor;
static bool8 sStatEditorExiting;

static const u8 sStatEditorStatNames[6][16] =
{
    _("HP"),
    _("ATTACK"),
    _("DEFENSE"),
    _("SPEED"),
    _("SP. ATTACK"),
    _("SP. DEFENSE")
};

static const u8 sStatEditorIVDataIds[6] =
{
    MON_DATA_HP_IV,
    MON_DATA_ATK_IV,
    MON_DATA_DEF_IV,
    MON_DATA_SPEED_IV,
    MON_DATA_SPATK_IV,
    MON_DATA_SPDEF_IV
};

static const u8 sStatEditorEVDataIds[6] =
{
    MON_DATA_HP_EV,
    MON_DATA_ATK_EV,
    MON_DATA_DEF_EV,
    MON_DATA_SPEED_EV,
    MON_DATA_SPATK_EV,
    MON_DATA_SPDEF_EV
};

static u16 StatEditor_GetTotalEVs(struct Pokemon *mon)
{
    u16 total = 0;
    u8 i;

    for (i = 0; i < 6; i++)
        total += GetMonData(mon, sStatEditorEVDataIds[i], NULL);

    return total;
}

static void StatEditor_AdjustStat(struct Pokemon *mon, s16 change)
{
    u8 dataId;
    u16 value;
    s16 newValue;

    if (sStatEditorCursor < 6)
    {
        // IV editing: 0-31
        dataId = sStatEditorIVDataIds[sStatEditorCursor];
        value = GetMonData(mon, dataId, NULL);

        newValue = value + change;

        if (newValue > 31)
            newValue = 31;
        else if (newValue < 0)
            newValue = 0;

        value = newValue;
        SetMonData(mon, dataId, &value);
    }
    else
    {
        // EV editing: 0-252 per stat, with no total EV limit
        dataId = sStatEditorEVDataIds[sStatEditorCursor - 6];
        value = GetMonData(mon, dataId, NULL);

        newValue = value + change;

        if (newValue > 252)
            newValue = 252;
        else if (newValue < 0)
            newValue = 0;

        value = newValue;
        SetMonData(mon, dataId, &value);
    }

    CalculateMonStats(mon);
}

static void StatEditor_ToggleAbility(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES, NULL);
    u8 abilityNum;

    if (gSpeciesInfo[species].abilities[0] == gSpeciesInfo[species].abilities[1])
        return;

    abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM, NULL);
    abilityNum = (abilityNum == 0) ? 1 : 0;

    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
}

static void StatEditor_AdjustNature(struct Pokemon *mon, s16 change)
{
    s16 nature = GetNature(mon);

    nature = (nature + change) % NUM_NATURES;

    if (nature < 0)
        nature += NUM_NATURES;

    SetMonNature(mon, nature);
}

static void StatEditor_Draw(void)
{
    struct Pokemon *mon = &gPlayerParty[sStatEditorPartySlot];
    u8 i;
    u16 value;
    u8 abilityNum;
    u16 species;
    u8 ivString[4];
    u8 evString[4];

    FillWindowPixelBuffer(sStatEditorWindowId, PIXEL_FILL(1));

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextStatEditor, 8, 2, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextIVs, 105, 18, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextEVs, 160, 18, TEXT_SKIP_DRAW, NULL);

    for (i = 0; i < 6; i++)
    {
        if (sStatEditorCursor == i)
            AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
                (const u8 *)">", 0, 30 + i * 13, TEXT_SKIP_DRAW, NULL);

        if (sStatEditorCursor == i + 6)
            AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
                (const u8 *)">", 145, 30 + i * 13, TEXT_SKIP_DRAW, NULL);

        value = GetMonData(mon, sStatEditorIVDataIds[i], NULL);
        AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
            sStatEditorStatNames[i], 8, 30 + i * 13, TEXT_SKIP_DRAW, NULL);

        ConvertIntToDecimalStringN(ivString, value, STR_CONV_MODE_RIGHT_ALIGN, 2);
        AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
            ivString, 105, 30 + i * 13, TEXT_SKIP_DRAW, NULL);

        value = GetMonData(mon, sStatEditorEVDataIds[i], NULL);
        ConvertIntToDecimalStringN(evString, value, STR_CONV_MODE_RIGHT_ALIGN, 3);
        AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
            evString, 160, 30 + i * 13, TEXT_SKIP_DRAW, NULL);
    }

    species = GetMonData(mon, MON_DATA_SPECIES, NULL);
    abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM, NULL);

    if (sStatEditorCursor == 12)
        AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
            (const u8 *)">", 0, 108, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextNature, 8, 108, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        gNatureNamePointers[GetNature(mon)],
        72, 108, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextAbility, 8, 120, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        gAbilityNames[gSpeciesInfo[species].abilities[abilityNum]],
        72, 120, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(sStatEditorWindowId, FONT_NORMAL,
        sTextControls, 8, 134, TEXT_SKIP_DRAW, NULL);

    CopyWindowToVram(sStatEditorWindowId, COPYWIN_FULL);
}

static const struct WindowTemplate sStatEditorWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 2,
        .width = 26,
        .height = 18,
        .paletteNum = 7,
        .baseBlock = 1
    },
    DUMMY_WIN_TEMPLATE
};

void StartStatEditor(void)
{
    sStatEditorPartySlot = gSpecialVar_0x8004;
    sStatEditorCursor = 0;
    sStatEditorExiting = FALSE;

    LockPlayerFieldControls();
    CreateTask(Task_StatEditor, 10);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void Task_StatEditor(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    StatEditor_Init();
    DestroyTask(taskId);
}

static void CB2_StatEditor(void)
{
    struct Pokemon *mon = &gPlayerParty[sStatEditorPartySlot];

    if (sStatEditorExiting)
    {
        if (gPaletteFade.active)
        {
            UpdatePaletteFade();
            return;
        }

        FreeAllWindowBuffers();
        Free(GetBgTilemapBuffer(0));
        UnlockPlayerFieldControls();
        SetMainCallback2(CB2_ReturnToField);
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        StatEditor_Exit();
        return;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sStatEditorCursor = (sStatEditorCursor + 12) % 13;
        StatEditor_Draw();
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sStatEditorCursor = (sStatEditorCursor + 1) % 13;
        StatEditor_Draw();
    }
    else if (JOY_HELD(DPAD_LEFT))
    {
        if (sStatEditorCursor == 12)
            StatEditor_AdjustNature(mon, -1);
        else
            StatEditor_AdjustStat(mon, -1);

        StatEditor_Draw();
    }
    else if (JOY_HELD(DPAD_RIGHT))
    {
        if (sStatEditorCursor == 12)
            StatEditor_AdjustNature(mon, 1);
        else
            StatEditor_AdjustStat(mon, 1);

        StatEditor_Draw();
    }
    else if (JOY_HELD(L_BUTTON))
    {
        if (sStatEditorCursor == 12)
            StatEditor_AdjustNature(mon, -10);
        else
            StatEditor_AdjustStat(mon, -10);

        StatEditor_Draw();
    }
    else if (JOY_HELD(R_BUTTON))
    {
        if (sStatEditorCursor == 12)
            StatEditor_AdjustNature(mon, 10);
        else
            StatEditor_AdjustStat(mon, 10);

        StatEditor_Draw();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        StatEditor_ToggleAbility(mon);
        StatEditor_Draw();
    }

    UpdatePaletteFade();
}

static void StatEditor_Exit(void)
{
    sStatEditorExiting = TRUE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void VBlankCB_StatEditor(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void StatEditor_Init(void)
{
    struct BgTemplate bgTemplate =
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    };

    ResetBgsAndClearDma3BusyFlags(FALSE);
    InitBgsFromTemplates(0, &bgTemplate, 1);
    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));

    InitWindows(sStatEditorWindowTemplates);
    DeactivateAllTextPrinters();

    sStatEditorWindowId = 0;

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(7), PLTT_SIZE_4BPP);

    PutWindowTilemap(sStatEditorWindowId);
    DrawStdWindowFrame(sStatEditorWindowId, FALSE);
    FillWindowPixelBuffer(sStatEditorWindowId, PIXEL_FILL(1));
    CopyWindowToVram(sStatEditorWindowId, COPYWIN_FULL);

    ShowBg(0);
    StatEditor_Draw();

    SetVBlankCallback(VBlankCB_StatEditor);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetMainCallback2(CB2_StatEditor);
}