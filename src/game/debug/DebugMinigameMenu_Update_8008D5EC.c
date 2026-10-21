#include "ctx.h"
#include "game.h"
#include "pad.h"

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

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern u8 D_800A654C_strMiniGameTitle[];
extern u8 D_800A655C_strFmtS[];
extern s32 D_800B36E0_debugMinigameRows[];
extern s32 D_800B3690_debugMinigameCursor;
extern s32 D_800B3694_debugSceneNames[];
extern s32 D_800B36C0_debugDemoNames[];
extern s32 D_800B36D8_debugSceneIdx;
extern s32 D_800B36DC_debugDemoIdx;
extern s32 D_800B36EC_debugSceneRow;
extern s32 D_800B36F0_debugDemoRow;
extern void DebugText_SetPosThunk_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(u8 *, ...);
extern void Sound_PlaySE_800878D0(s32);

// Per-frame step of the debug MINI GAME menu (mode 6). Also holds the dead
// scene picker ("DEMO   OP", "DEMO   INTER", "DEMO   TITLE", "DEMO   TAKEOFF",
// "DEMO   END1".."END3", "DEMO   JUNGLE", "DEMO   SFIN_D2", "DEMO   END_TEST" =
// scene indexes 0..9) and demo picker ("PLAY   DEMO1".."5"); the cursor never reaches them.
s32 DebugMinigameMenu_Update_8008D5EC(void) {
    s32 i;
    s32 btn;
    s32 b0;

    DebugText_SetPosThunk_8008CD40(0x82, 0x46);
    DebugText_PrintfForced_8008CCDC(D_800A654C_strMiniGameTitle);

    for (i = 0; i < 2; i++) {
        DebugText_SetPosThunk_8008CD40(0xA0, 0x6C + i * 15);
        DebugText_PrintfForced_8008CCDC(D_800A655C_strFmtS, D_800B36E0_debugMinigameRows[i]);
    }

    ((PolyG4 *)D_800EC410_game.prim)->len = 8;
    ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
    ((PolyG4 *)D_800EC410_game.prim)->code |= 2;
    ((PolyG4 *)D_800EC410_game.prim)->x0 = 0x90;
    ((PolyG4 *)D_800EC410_game.prim)->y0 = D_800B3690_debugMinigameCursor * 15 + 0x6E;
    ((PolyG4 *)D_800EC410_game.prim)->x1 = 0x108;
    ((PolyG4 *)D_800EC410_game.prim)->y1 = D_800B3690_debugMinigameCursor * 15 + 0x6E;
    ((PolyG4 *)D_800EC410_game.prim)->x2 = 0x90;
    ((PolyG4 *)D_800EC410_game.prim)->y2 = D_800B3690_debugMinigameCursor * 15 + 0x75;
    ((PolyG4 *)D_800EC410_game.prim)->x3 = 0x108;
    ((PolyG4 *)D_800EC410_game.prim)->y3 = D_800B3690_debugMinigameCursor * 15 + 0x75;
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
    b0 = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (b0 & 0x800) {
        Sound_PlaySE_800878D0(2);

        if (D_800B3690_debugMinigameCursor < 2) {
            return D_800B3690_debugMinigameCursor;
        }
    } else if (b0 & 0x100) {
        Sound_PlaySE_800878D0(2);
        return 999;
    } else if (b0 & 0x1000) {
        Sound_PlaySE_800878D0(0);

        if (--D_800B3690_debugMinigameCursor < 0) {
            D_800B3690_debugMinigameCursor = 1;
        }
    } else if (b0 & 0x4000) {
        Sound_PlaySE_800878D0(0);

        if (++D_800B3690_debugMinigameCursor >= 2) {
            D_800B3690_debugMinigameCursor = 0;
        }
    }

    if (D_800B3690_debugMinigameCursor == 3) {
        for (i = 0; D_800B3694_debugSceneNames[i] != 0; i++) {
        }

        i--;
        btn = D_800E53E0_pad.changed & D_800E53E0_pad.held;
        if (btn & 0x8000) {
            D_800B36D8_debugSceneIdx--;
        } else if (btn & 0x2000) {
            D_800B36D8_debugSceneIdx++;
        }

        if (D_800B36D8_debugSceneIdx < 0) {
            D_800B36D8_debugSceneIdx = 0;
        } else if (i < D_800B36D8_debugSceneIdx) {
            D_800B36D8_debugSceneIdx = i;
        }

        D_800B36EC_debugSceneRow = D_800B3694_debugSceneNames[D_800B36D8_debugSceneIdx];
    }

    if (D_800B3690_debugMinigameCursor == 4) {
        for (i = 0; D_800B36C0_debugDemoNames[i] != 0; i++) {
        }

        i--;
        btn = D_800E53E0_pad.changed & D_800E53E0_pad.held;
        if (btn & 0x8000) {
            D_800B36DC_debugDemoIdx--;
        } else if (btn & 0x2000) {
            D_800B36DC_debugDemoIdx++;
        }

        if (D_800B36DC_debugDemoIdx < 0) {
            D_800B36DC_debugDemoIdx = 0;
        } else if (i < D_800B36DC_debugDemoIdx) {
            D_800B36DC_debugDemoIdx = i;
        }

        D_800B36F0_debugDemoRow = D_800B36C0_debugDemoNames[D_800B36DC_debugDemoIdx];
    }

    return -1;
}
