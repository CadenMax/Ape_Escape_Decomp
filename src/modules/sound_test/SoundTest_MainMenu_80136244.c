#include "ctx.h"
#include "pad.h"
#include "game.h"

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
extern Pad D_800E53E0_pad;
extern u8 D_80136AA0_strMainMenu[];
extern u8 D_80136AB8_strFmtS[];
extern s32 D_80136FC4_menuItems[];
extern s32 D_80136B40_sightSet;
extern s32 D_80136B44_seId;
extern s32 D_80136B48_bgmMuted;
extern s32 D_80136B4C_page;
extern s32 D_80136B50_menuRow;
extern Rec D_80136B54_sightSets[];
extern u16 D_80136FB4_sightLoadList;
extern void DebugText_SetPosThunk_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(u8 *, ...);
extern void Sound_PlaySE_800878D0(s32);
extern void Load_StartList_80011194(u16 *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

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
