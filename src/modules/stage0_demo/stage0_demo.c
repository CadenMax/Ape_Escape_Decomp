// stage0_demo.c: the "STAGE0 Demo" screen (mode 7), 0x80136000-0x801363D4, Stage0Demo_Main_80136000 ..
// Stage0Demo_Update_80136350 in address order (4 functions). One of the developers' original files, recovered from
// the link layout: it opens the module, at its load address; it runs to the end of the module's code, where the
// data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of its function starts could
// begin an object unseen (16-aligned, no padding before them); none of them shows anything either way, so it is one
// file as far as the layout shows. The file name is ours: no string in the module names a source file. One setting
// builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_801363E0_clearRect;
extern Pad D_800E53E0_pad;
extern char D_801363E8_strStage0Demo[];
extern char D_801363FC_strPushStart[];

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void Load_StartTable_80011104(s32, s32);
extern void DebugText_Log_8008D144(char *, s32);

// called with an argument here; every other caller passes none
extern s32 Load_Poll_800116C0();

extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0(char *, ...);
extern s32 Sound_PlaySE_800878D0(s32);

s32 Stage0Demo_Run_801361D0(s32 arg0);
s32 Stage0Demo_Update_80136350(s32 arg0);

// Game mode 7 (bns.00C800). Unused: nothing sets mode 7. Runs Stage0Demo_Run(0), which draws "STAGE0 Demo (0)" /
// "Push Start" until Start, then goes to mode 9 (level select). Checked in PCSX-Redux.
s32 Stage0Demo_Main_80136000(void) {
    Stage0Demo_Run_801361D0(0);
    D_800EC410_game.gameMode = 9;
    return 0;
}

// Unused (no caller). Starts loading room 0's file list (Load_StartTable(1, 0)) and presents frames until
// Load_Poll < 0, then clears game.room.
s32 Stage0Demo_LoadRoom0_80136038(void) {
    Unk8 rect;
    s32 idx;

    rect = D_801363E0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    Load_StartTable_80011104(1, 0);
    DebugText_Log_8008D144(0, -1);

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Load_Poll_800116C0(0) < 0) {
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

    D_800EC410_game.room = 0;
    return 0;
}

// Clears the screen, then each frame runs Stage0Demo_Update(arg0) until it returns < 0.
s32 Stage0Demo_Run_801361D0(s32 arg0) {
    Unk8 rect;
    s32 idx;

    rect = D_801363E0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Stage0Demo_Update_80136350(arg0) < 0) {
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

    return 0;
}

// Draws "STAGE0 Demo (arg0)" and "Push Start" with DebugText (blank unless debugText is on). Start plays SE 2
// and returns -1 (exit); otherwise 0.
s32 Stage0Demo_Update_80136350(s32 arg0) {
    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0(D_801363E8_strStage0Demo, arg0);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_801363FC_strPushStart);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        return -1;
    }

    return 0;
}
