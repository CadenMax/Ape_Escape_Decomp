// sound_test.c: the Sound Test (mode 5), 0x80136000-0x80136A74, SoundTest_Main_80136000 ..
// SoundTest_SightTest_8013684C in address order (5 functions). One of the developers' original files, recovered
// from the link layout: it opens the module, at its load address; it runs to the end of the module's code, where
// the data begins (build/tu-map/bns.tsv). None of its other function starts is 16-aligned, and every object starts
// 16-aligned here, so nothing inside can begin another object. The file name is ours: no string in the module names
// a source file. It builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole
// file: most of it with GCC 2.8.1 -O2 -G0 and gas; SoundTest_Main_80136000: GCC 2.8.1 -O2 -G0 -mhard-float with
// maspsx.
#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} PolyG4;

typedef struct {
    u8 name[0x10]; // row name, e.g. "AWORLD", "SELECT", "END1", "LABDEMO" (not all stages)
    u8 name2[8]; // second name printed beside it, e.g. "KIDZ13", "LAB02"
    u16 val; // HED file id written into D_80136FB4_sightLoadList (kind 2) for main's Load_StartList_80011194
} Rec;

extern Game D_800EC410_game;
extern Unk8 D_80136A80_clearRect;
extern s32 D_80136B40_sightSet;
extern s32 D_80136B4C_page;
extern s32 D_80136B50_menuRow;
extern Pad D_800E53E0_pad;
extern u8 D_80136AA0_strMainMenu[];
extern u8 D_80136AB8_strFmtS[];
extern s32 D_80136FC4_menuItems[];
extern s32 D_80136B44_seId;
extern s32 D_80136B48_bgmMuted;
extern Rec D_80136B54_sightSets[];
extern u16 D_80136FB4_sightLoadList;
extern char D_80136ABC_strCommonTest[];
extern char D_80136ACC_strAllSeStop[];
extern char D_80136AE4_strExit[];
extern char D_80136AF8_strSeStatus[];
extern s32 D_80136FD0_commonSeB;
extern s32 D_80136FD4_commonSeNo;
extern s32 D_80136FD8_commonSeV;
extern s32 D_80136FDC_sightSeB;
extern s32 D_80136FE0_sightSeNo;
extern s32 D_80136FE4_sightSeV;
extern char D_80136B18_strSightTest[];
extern char D_80136B28_strBgmMute[];

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern void DebugText_SetPosThunk_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(u8 *, ...);
extern s32 Sound_PlaySE_800878D0(s32);
extern void Load_StartList_80011194(u16 *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0(char *, ...);
extern void Sound_StopAllSE_800A350C(s32);
extern void Sound_GetSEInfo_80088620(s32, s32 *, s32 *);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_SetVolume_800863BC(s32, s32);

s32 SoundTest_Update_801361BC(void);
s32 SoundTest_MainMenu_80136244(void);
s32 SoundTest_CommonTest_80136698(void);
s32 SoundTest_SightTest_8013684C(void);

// Sound Test debug menu (KKIIDDZZ.BNS module 0x00B800); see
// docs/sound-test.md. Clears the screen (ResetGraph / ClearImage / DrawSync),
// runs SoundTest_Update each frame until it returns < 0, then sets the next
// game mode D_800EC410_game+0x8128 to 3.
s32 SoundTest_Main_80136000(void) {
    Unk8 rect;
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
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.gameMode = 3;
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
    ((PolyG4 *)D_800EC410_game.prim)->len = 8;
    ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
    ((PolyG4 *)D_800EC410_game.prim)->code |= 2;
    ((PolyG4 *)D_800EC410_game.prim)->x0 = 0x90;
    ((PolyG4 *)D_800EC410_game.prim)->y0 = D_80136B50_menuRow * 20 + 0x66;
    ((PolyG4 *)D_800EC410_game.prim)->x1 = 0x108;
    ((PolyG4 *)D_800EC410_game.prim)->y1 = D_80136B50_menuRow * 20 + 0x66;
    ((PolyG4 *)D_800EC410_game.prim)->x2 = 0x90;
    ((PolyG4 *)D_800EC410_game.prim)->y2 = D_80136B50_menuRow * 20 + 0x6D;
    ((PolyG4 *)D_800EC410_game.prim)->x3 = 0x108;
    ((PolyG4 *)D_800EC410_game.prim)->y3 = D_80136B50_menuRow * 20 + 0x6D;
    ((PolyG4 *)D_800EC410_game.prim)->r0 = 0xF5;
    ((PolyG4 *)D_800EC410_game.prim)->g0 = 0xDC;
    ((PolyG4 *)D_800EC410_game.prim)->b0 = 0xC8;
    ((PolyG4 *)D_800EC410_game.prim)->r1 = 0xE6;
    ((PolyG4 *)D_800EC410_game.prim)->g1 = 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->b1 = 0x28;
    ((PolyG4 *)D_800EC410_game.prim)->r2 = 0xC4;
    ((PolyG4 *)D_800EC410_game.prim)->g2 = 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->b2 = 0x3C;
    ((PolyG4 *)D_800EC410_game.prim)->r3 = 0x5F;
    ((PolyG4 *)D_800EC410_game.prim)->g3 = 0xA;
    ((PolyG4 *)D_800EC410_game.prim)->b3 = 8;
    ((PolyG4 *)D_800EC410_game.prim)->addr = ((Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot)->addr;
    ((Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot)->addr = (u32)D_800EC410_game.prim;
    D_800EC410_game.prim = (PolyG4 *)((u8 *)D_800EC410_game.prim + 0x24);
    pad = &D_800E53E0_pad;
    b0 = pad->held & pad->changed;
    if (b0 & 0x800) {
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
            D_80136FB4_sightLoadList = D_80136B54_sightSets[D_80136B40_sightSet].val;
            D_80136B48_bgmMuted = 0;
            Load_StartList_80011194(&D_80136FB4_sightLoadList);

            while (Load_Poll_800116C0() >= 0) {
                Cd_Manage_800125B8();
            }

            return 0;
        }
    } else {
        btn = pad->repeat;
        if (btn & 0x1000) {
            Sound_PlaySE_800878D0(0);

            if (--D_80136B50_menuRow < 0) {
                D_80136B50_menuRow = 2;
            }
        } else if (btn & 0x4000) {
            Sound_PlaySE_800878D0(0);

            if (++D_80136B50_menuRow >= 3) {
                D_80136B50_menuRow = 0;
            }
        } else if (btn & 0x8000) {
            Sound_PlaySE_800878D0(0);

            if (--D_80136B40_sightSet < 0) {
                D_80136B40_sightSet = 0x2A;
            }
        } else if (btn & 0x2000) {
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
    DebugText_Printf_8008C7D0(D_80136ABC_strCommonTest);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0(D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        return 0;
    }

    if (D_800E53E0_pad.repeat & 0x1000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0) {
            D_80136B44_seId = 0xAB;
        }
    } else if (D_800E53E0_pad.repeat & 0x4000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xAC) {
            D_80136B44_seId = 0;
        }
    } else if (D_800E53E0_pad.repeat & 0x80) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x20) {
        D_80136FD8_commonSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x100) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FD0_commonSeB, &D_80136FD4_commonSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0(D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FD0_commonSeB, D_80136FD4_commonSeNo, D_80136FD8_commonSeV);
    return 0;
}

// "Sight Test": like the Common Test but for SE 0xAC..0xC4, after MainMenu loaded the chosen
// set's file as sound bank kind 2, plus R1 to mute/unmute the BGM (volume 0 / 0x30). Start returns and
// calls main's Sound_StopAndUnload_800870A8(1), which stops the BGM, SEs and loops and closes the banks.
s32 SoundTest_SightTest_8013684C(void) {
    s32 temp;

    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0(D_80136B18_strSightTest);
    DebugText_SetPos_8008C4A0(0x82, 0xB4);
    DebugText_Printf_8008C7D0(D_80136B28_strBgmMute);
    DebugText_SetPos_8008C4A0(0x82, 0xC4);
    DebugText_Printf_8008C7D0(D_80136ACC_strAllSeStop);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_80136AE4_strExit);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        D_80136B4C_page = 0;
        Sound_StopAndUnload_800870A8(1);
        return 0;
    }

    if (D_800E53E0_pad.repeat & 0x1000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId - 1;
        D_80136B44_seId = temp;

        if (temp < 0xAC) {
            D_80136B44_seId = 0xC4;
        }
    } else if (D_800E53E0_pad.repeat & 0x4000) {
        Sound_PlaySE_800878D0(0);
        temp = D_80136B44_seId + 1;
        D_80136B44_seId = temp;

        if (temp >= 0xC5) {
            D_80136B44_seId = 0xAC;
        }
    } else if (D_800E53E0_pad.repeat & 8) {
        if (D_80136B48_bgmMuted != 0) {
            Sound_SetVolume_800863BC(0x7F, 0x30);
        } else {
            Sound_SetVolume_800863BC(0x7F, 0);
        }

        D_80136B48_bgmMuted = D_80136B48_bgmMuted == 0;
    } else if (D_800E53E0_pad.repeat & 0x80) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x20) {
        D_80136FE4_sightSeV = Sound_PlaySE_800878D0(D_80136B44_seId);
    } else if (D_800E53E0_pad.repeat & 0x100) {
        Sound_StopAllSE_800A350C(0);
    }

    Sound_GetSEInfo_80088620(D_80136B44_seId, &D_80136FDC_sightSeB, &D_80136FE0_sightSeNo);
    DebugText_SetPos_8008C4A0(0x82, 0x82);
    DebugText_Printf_8008C7D0(D_80136AF8_strSeStatus, D_80136B44_seId, D_80136FDC_sightSeB, D_80136FE0_sightSeNo, D_80136FE4_sightSeV);
    return 0;
}
