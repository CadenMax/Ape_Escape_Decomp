// sound_test.c: the Sound Test (mode 5), 0x80136000-0x80136A74, SoundTest_Main_80136000 ..
// SoundTest_SightTest_8013684C in address order (5 functions). One of the developers' original files, recovered
// from the link layout: it opens the overlay, at its load address; it runs to the end of the overlay's code, where
// the data begins (build/tu-map/bns.tsv). None of its other function starts is 16-aligned, and every object starts
// 16-aligned here, so nothing inside can begin another object. The file name is ours: no string in the overlay names
// a source file. It builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole
// file: most of it with GCC 2.8.1 -O2 -G0 and gas; SoundTest_Main_80136000: GCC 2.8.1 -O2 -G0 -mhard-float with
// maspsx.
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "ottag.h"
#include "libgpu.h"
#include "sound.h"
#include "cd.h"
#include "debug.h"
#include "libetc.h"

typedef struct {
    u8 name[0x10]; // row name, e.g. "AWORLD", "SELECT", "END1", "LABDEMO" (not all stages)
    u8 name2[8]; // second name printed beside it, e.g. "KIDZ13", "LAB02"
    u16 val; // HED file id written into D_80136FB4_sightLoadList (kind 2) for main's Load_StartList_80011194
} Rec;

s32 SoundTest_Update_801361BC(void);
s32 SoundTest_MainMenu_80136244(void);
s32 SoundTest_CommonTest_80136698(void);
s32 SoundTest_SightTest_8013684C(void);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
RECT D_80136A80_clearRect = { 0, 0, 384, 512 };
s32 D_80136B40_sightSet = 0;
s32 D_80136B4C_page = 0;
s32 D_80136B50_menuRow = 0;
u8 D_80136AA0_strMainMenu[] = "`4Sound Test Main Menu\n";
u8 D_80136AB8_strFmtS[] = "%s";
char *D_80136FC4_menuItems[3] = { "RETURN", "COMMON", "SIGHT" };
s32 D_80136B44_seId = 0;
s32 D_80136B48_bgmMuted = 0;
Rec D_80136B54_sightSets[] = {
    { { 65, 87, 79, 82, 76, 68, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 50, 0, 0 }, 89 },
    { { 68, 73, 78, 79, 87, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 48, 0, 0 }, 92 },
    { { 68, 73, 78, 79, 87, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 52, 0, 0 }, 95 },
    { { 68, 73, 78, 79, 87, 66, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 53, 0, 0 }, 98 },
    { { 74, 85, 78, 71, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 50, 0, 0 }, 103 },
    { { 74, 85, 78, 71, 76, 69, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 49, 0, 0 }, 108 },
    { { 82, 85, 73, 78, 83, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 55, 0, 0 }, 115 },
    { { 82, 85, 73, 78, 83, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 56, 0, 0 }, 124 },
    { { 75, 65, 73, 71, 65, 78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 54, 0, 0 }, 133 },
    { { 83, 85, 73, 67, 89, 85, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 48, 0, 0 }, 138 },
    { { 87, 79, 82, 77, 72, 76, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 53, 0, 0 }, 143 },
    { { 83, 78, 79, 87, 89, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 51, 0, 0 }, 154 },
    { { 83, 78, 79, 87, 89, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 50, 0, 0 }, 157 },
    { { 83, 78, 79, 87, 89, 66, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 52, 49, 0, 0 }, 160 },
    { { 83, 78, 79, 87, 89, 67, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 55, 0, 0 }, 165 },
    { { 83, 78, 79, 87, 89, 67, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 56, 0, 0 }, 168 },
    { { 67, 73, 86, 73, 76, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 48, 0, 0 }, 173 },
    { { 67, 73, 86, 73, 76, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 55, 0, 0 }, 180 },
    { { 67, 65, 83, 84, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 49, 0, 0 }, 191 },
    { { 77, 65, 67, 72, 73, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 54, 0, 0 }, 206 },
    { { 80, 76, 65, 78, 84, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 52, 48, 0, 0 }, 213 },
    { { 80, 76, 65, 78, 84, 66, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 51, 0, 0 }, 216 },
    { { 66, 85, 73, 76, 68, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 52, 0, 0 }, 229 },
    { { 65, 77, 85, 83, 69, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 56, 0, 0 }, 242 },
    { { 65, 77, 85, 83, 69, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 56, 0, 0 }, 245 },
    { { 65, 77, 85, 83, 69, 67, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 54, 0, 0 }, 248 },
    { { 65, 77, 85, 83, 69, 68, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 49, 51, 0, 0 }, 251 },
    { { 65, 77, 85, 83, 69, 68, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 56, 0, 0 }, 0x102 },
    { { 65, 77, 85, 83, 69, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 54, 0, 0 }, 0x107 },
    { { 65, 77, 85, 83, 69, 70, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 57, 0, 0 }, 0x10A },
    { { 65, 77, 85, 83, 69, 70, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 57, 0, 0 }, 0x115 },
    { { 68, 73, 77, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 55, 0, 0 }, 0x11E },
    { { 68, 73, 77, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 55, 0, 0 }, 0x121 },
    { { 69, 88, 83, 84, 71, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 50, 0, 0 }, 0x124 },
    { { 83, 69, 76, 69, 67, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 53, 0, 0 }, 0x136 },
    { { 69, 78, 68, 49, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 50, 57, 0, 0 }, 76 },
    { { 69, 78, 68, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 51, 51, 0, 0 }, 78 },
    { { 83, 84, 65, 71, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 76, 65, 66, 48, 50, 0, 0, 0 }, 80 },
    { { 76, 65, 66, 68, 69, 77, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 76, 65, 66, 48, 51, 0, 0, 0 }, 79 },
    { { 83, 84, 71, 69, 88, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 76, 65, 66, 48, 52, 0, 0, 0 }, 81 },
    { { 69, 88, 80, 76, 65, 78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 55, 0, 0 }, 27 },
    { { 69, 88, 80, 76, 65, 78, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 77, 79, 75, 85, 84, 69, 0, 0 }, 28 },
    { { 84, 73, 84, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 75, 73, 68, 90, 48, 49, 0, 0 }, 29 },
};
// One sound bank (kind 2): its file id is the chosen sight set's.
LoadEntry D_80136FB4_sightLoadList[] = { { 0x136, 2, 0x80146000 }, { 0, -1, 0 } };
char D_80136ABC_strCommonTest[] = "`4Common Test\n";
char D_80136ACC_strAllSeStop[] = "Select  All Se Stop\n";
char D_80136AE4_strExit[] = "Exit  Push Start\n";
char D_80136AF8_strSeStatus[] = "SE [%d]    B[%d] No[%d] V[%d]\n";
extern s32 D_80136FD0_commonSeB;
s32 D_80136FD4_commonSeNo;
s32 D_80136FD8_commonSeV;
s32 D_80136FDC_sightSeB;
s32 D_80136FE0_sightSeNo;
s32 D_80136FE4_sightSeV;
char D_80136B18_strSightTest[] = "`4Sight Test\n";
char D_80136B28_strBgmMute[] = "R1 bgm Mute on/off\n";

// Sound Test debug menu (KKIIDDZZ.BNS overlay 0x00B800); see
// docs/sound-test.md. Clears the screen (ResetGraph / ClearImage / DrawSync),
// runs SoundTest_Update each frame until it returns < 0, then sets the next
// game mode D_800EC410_game+0x8128 to 3.
s32 SoundTest_Main_80136000(void) {
    RECT rect;
    s32 idx;

    rect = D_80136A80_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_80136B40_sightSet = 0;
    D_800EC410_game.bufIdx = 0;
    D_80136B4C_page = 0;
    D_80136B50_menuRow = 0;
    D_800EC410_game.debugText |= 2;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (SoundTest_Update_801361BC() < 0) {
            break;
        }

        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.gameMode = GAME_MODE_TITLE;
    return 0;
}

// Runs the current page: 0 main menu, 1 Common Test, 2 Sight Test.
s32 SoundTest_Update_801361BC(void) {
    switch (D_80136B4C_page) {
    case 0:
        if (SoundTest_MainMenu_80136244() < 0) {
            return -1;
        }
        break;
    case 1:
        SoundTest_CommonTest_80136698();
        break;
    case 2:
        SoundTest_SightTest_8013684C();
        break;
    }

    return 0;
}

// "Sound Test Main Menu": rows RETURN / COMMON / SIGHT (Up/Down), with
// Left/Right choosing one of the 43 D_80136B54_sightSets rows for SIGHT (stage codes plus SELECT,
// END1/2, TITLE, ...). Start on RETURN leaves the menu (-1); on COMMON opens Common Test; on SIGHT
// loads that row's file (sound bank, load kind 2), waits for it, and opens Sight Test.
s32 SoundTest_MainMenu_80136244(void) {
    s32 i;
    s32 btn;
    s32 b0;
    Pad *pad;

    DebugText_SetPosThunk_8008CD40(0x64, 0x28);
    DebugText_PrintfForced_8008CCDC(D_80136AA0_strMainMenu);

    for (i = 0; i < 3; i++) {
        DebugText_SetPosThunk_8008CD40(0xA0, 0x64 + i * 20);
        DebugText_PrintfForced_8008CCDC(D_80136AB8_strFmtS, D_80136FC4_menuItems[i]);
    }

    DebugText_SetPosThunk_8008CD40(0xBE, 0x96);
    DebugText_PrintfForced_8008CCDC(D_80136AB8_strFmtS, D_80136B54_sightSets[D_80136B40_sightSet].name);
    DebugText_SetPosThunk_8008CD40(0x104, 0x96);
    DebugText_PrintfForced_8008CCDC(D_80136AB8_strFmtS, D_80136B54_sightSets[D_80136B40_sightSet].name2);
    setlen(D_800EC410_game.prim, 8);
    ((POLY_G4 *)D_800EC410_game.prim)->code = GPU_CODE_POLY_G4;
    ((POLY_G4 *)D_800EC410_game.prim)->code |= 2;
    ((POLY_G4 *)D_800EC410_game.prim)->x0 = 0x90;
    ((POLY_G4 *)D_800EC410_game.prim)->y0 = D_80136B50_menuRow * 20 + 0x66;
    ((POLY_G4 *)D_800EC410_game.prim)->x1 = 0x108;
    ((POLY_G4 *)D_800EC410_game.prim)->y1 = D_80136B50_menuRow * 20 + 0x66;
    ((POLY_G4 *)D_800EC410_game.prim)->x2 = 0x90;
    ((POLY_G4 *)D_800EC410_game.prim)->y2 = D_80136B50_menuRow * 20 + 0x6D;
    ((POLY_G4 *)D_800EC410_game.prim)->x3 = 0x108;
    ((POLY_G4 *)D_800EC410_game.prim)->y3 = D_80136B50_menuRow * 20 + 0x6D;
    ((POLY_G4 *)D_800EC410_game.prim)->r0 = 0xF5;
    ((POLY_G4 *)D_800EC410_game.prim)->g0 = 0xDC;
    ((POLY_G4 *)D_800EC410_game.prim)->b0 = 0xC8;
    ((POLY_G4 *)D_800EC410_game.prim)->r1 = 0xE6;
    ((POLY_G4 *)D_800EC410_game.prim)->g1 = 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->b1 = 0x28;
    ((POLY_G4 *)D_800EC410_game.prim)->r2 = 0xC4;
    ((POLY_G4 *)D_800EC410_game.prim)->g2 = 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->b2 = 0x3C;
    ((POLY_G4 *)D_800EC410_game.prim)->r3 = 0x5F;
    ((POLY_G4 *)D_800EC410_game.prim)->g3 = 0xA;
    ((POLY_G4 *)D_800EC410_game.prim)->b3 = 8;
    addPrim(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800EC410_game.prim);
    D_800EC410_game.prim = D_800EC410_game.prim + sizeof(POLY_G4);
    pad = &D_800E53E0_pad;
    b0 = pad->held & pad->changed;
    if (b0 & PAD_START) {
        Sound_PlaySE_800878D0(2);

        if (D_80136B50_menuRow == 0) {
            return -1;
        }

        if (D_80136B50_menuRow == 1) {
            D_80136B4C_page = D_80136B50_menuRow;
            D_80136B44_seId = 0;
        } else {
            D_80136B4C_page = 2;
            D_80136B44_seId = 0xAC;
            D_80136FB4_sightLoadList[0].file = D_80136B54_sightSets[D_80136B40_sightSet].val;
            D_80136B48_bgmMuted = 0;
            Load_StartList_80011194(D_80136FB4_sightLoadList);

            while (Load_Poll_800116C0() >= 0) {
                Cd_Manage_800125B8();
            }

            return 0;
        }
    } else {
        btn = pad->repeat;
        if (btn & PAD_UP) {
            Sound_PlaySE_800878D0(0);

            if (--D_80136B50_menuRow < 0) {
                D_80136B50_menuRow = 2;
            }
        } else if (btn & PAD_DOWN) {
            Sound_PlaySE_800878D0(0);

            if (++D_80136B50_menuRow >= 3) {
                D_80136B50_menuRow = 0;
            }
        } else if (btn & PAD_LEFT) {
            Sound_PlaySE_800878D0(0);

            if (--D_80136B40_sightSet < 0) {
                D_80136B40_sightSet = 0x2A;
            }
        } else if (btn & PAD_RIGHT) {
            Sound_PlaySE_800878D0(0);

            if (++D_80136B40_sightSet >= 0x2B) {
                D_80136B40_sightSet = 0;
            }
        }
    }

    return 0;
}

// "Common Test": Up/Down choose SE 0..0xAB, Circle/Square play it, Select
// stops all SEs, Start returns to the main menu. Prints
// "SE [id] B[prog] No[key] V[handle]": Sound_GetSEInfo's prog / key of the SE table entry and
// the handle the last Sound_PlaySE returned. Nothing is loaded for this page.
s32 SoundTest_CommonTest_80136698(void) {
    s32 temp;

    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0((s8 *)D_80136ABC_strCommonTest);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0((s8 *)D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0((s8 *)D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & PAD_START) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        return 0;
    }

    if (D_800E53E0_pad.repeat & PAD_UP) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0) {
            D_80136B44_seId = 0xAB;
        }
    } else if (D_800E53E0_pad.repeat & PAD_DOWN) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xAC) {
            D_80136B44_seId = 0;
        }
    } else if (D_800E53E0_pad.repeat & PAD_SQUARE) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & PAD_CIRCLE) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & PAD_SELECT) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FD0_commonSeB, &D_80136FD4_commonSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0((s8 *)D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FD0_commonSeB, D_80136FD4_commonSeNo, D_80136FD8_commonSeV);
    return 0;
}

// "Sight Test": like the Common Test but for SE 0xAC..0xC4, after MainMenu loaded the chosen
// set's file as sound bank kind 2, plus R1 to mute/unmute the BGM (volume 0 / 0x30). Start returns and
// calls main's Sound_StopAndUnload_800870A8(1), which stops the BGM, SEs and loops and closes the banks.
s32 SoundTest_SightTest_8013684C(void) {
    s32 temp;

    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0((s8 *)D_80136B18_strSightTest);
    DebugText_SetPos_8008C4A0(0x82, 0xB4);
    DebugText_Printf_8008C7D0((s8 *)D_80136B28_strBgmMute);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0((s8 *)D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0((s8 *)D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & PAD_START) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        Sound_StopAndUnload_800870A8(SOUND_UNLOAD_KEEP_BANK0);
        return 0;
    }

    if (D_800E53E0_pad.repeat & PAD_UP) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0xAC) {
            D_80136B44_seId = 0xC4;
        }
    } else if (D_800E53E0_pad.repeat & PAD_DOWN) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xC5) {
            D_80136B44_seId = 0xAC;
        }
    } else if (D_800E53E0_pad.repeat & PAD_R1) {
        if (D_80136B48_bgmMuted != 0) {
            Sound_SetVolume_800863BC(0x7F, 0x30);
        } else {
            Sound_SetVolume_800863BC(0x7F, 0);
        }

        D_80136B48_bgmMuted = D_80136B48_bgmMuted == 0;
    } else if (D_800E53E0_pad.repeat & PAD_SQUARE) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & PAD_CIRCLE) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & PAD_SELECT) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FDC_sightSeB, &D_80136FE0_sightSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0((s8 *)D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FDC_sightSeB, D_80136FE0_sightSeNo, D_80136FE4_sightSeV);
    return 0;
}
