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

extern Game D_800EC410;
extern Pad D_800E53E0;
extern u8 D_800A654C[];
extern u8 D_800A655C[];
extern s32 D_800B36E0[];
extern s32 D_800B3690;
extern s32 D_800B3694_debugSceneNames[];
extern s32 D_800B36C0_debugDemoNames[];
extern s32 D_800B36D8;
extern s32 D_800B36DC;
extern s32 D_800B36EC;
extern s32 D_800B36F0;
extern void DebugText_SetPosForced_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(u8 *, ...);
extern void Sound_PlaySE_800878D0(s32);

// Per-frame step of the debug MINI GAME menu (mode 6). Also holds the dead
// scene picker ("DEMO OP", "INTER", "TITLE", "TAKEOFF", "END1".."END3",
// "JUNGLE", "SFIN_D2", "END_TEST" = cutscene scenes 0..9) and demo picker
// ("PLAY DEMO1".."5").
s32 DebugMinigameMenu_Update_8008D5EC(void) {
    s32 i;
    s32 btn;
    s32 b0;

    DebugText_SetPosForced_8008CD40(0x82, 0x46);
    DebugText_PrintfForced_8008CCDC(D_800A654C);
    for (i = 0; i < 2; i++) {
        DebugText_SetPosForced_8008CD40(0xA0, 0x6C + i * 15);
        DebugText_PrintfForced_8008CCDC(D_800A655C, D_800B36E0[i]);
    }
    ((PolyG4 *)D_800EC410.prim)->len = 8;
    ((PolyG4 *)D_800EC410.prim)->code = 0x38;
    ((PolyG4 *)D_800EC410.prim)->code |= 2;
    ((PolyG4 *)D_800EC410.prim)->x0 = 0x90;
    ((PolyG4 *)D_800EC410.prim)->y0 = D_800B3690 * 15 + 0x6E;
    ((PolyG4 *)D_800EC410.prim)->x1 = 0x108;
    ((PolyG4 *)D_800EC410.prim)->y1 = D_800B3690 * 15 + 0x6E;
    ((PolyG4 *)D_800EC410.prim)->x2 = 0x90;
    ((PolyG4 *)D_800EC410.prim)->y2 = D_800B3690 * 15 + 0x75;
    ((PolyG4 *)D_800EC410.prim)->x3 = 0x108;
    ((PolyG4 *)D_800EC410.prim)->y3 = D_800B3690 * 15 + 0x75;
    ((PolyG4 *)D_800EC410.prim)->r0 = 0xF5;
    ((PolyG4 *)D_800EC410.prim)->g0 = 0xDC;
    ((PolyG4 *)D_800EC410.prim)->b0 = 0xC8;
    ((PolyG4 *)D_800EC410.prim)->r1 = 0xE6;
    ((PolyG4 *)D_800EC410.prim)->g1 = 0x46;
    ((PolyG4 *)D_800EC410.prim)->b1 = 0x28;
    ((PolyG4 *)D_800EC410.prim)->r2 = 0xC4;
    ((PolyG4 *)D_800EC410.prim)->g2 = 0x46;
    ((PolyG4 *)D_800EC410.prim)->b2 = 0x3C;
    ((PolyG4 *)D_800EC410.prim)->r3 = 0x5F;
    ((PolyG4 *)D_800EC410.prim)->g3 = 0xA;
    ((PolyG4 *)D_800EC410.prim)->b3 = 8;
    ((PolyG4 *)D_800EC410.prim)->addr = ((Tag *)D_800EC410.db[D_800EC410.bufIdx].ot)->addr;
    ((Tag *)D_800EC410.db[D_800EC410.bufIdx].ot)->addr = (u32)D_800EC410.prim;
    D_800EC410.prim = (PolyG4 *)((u8 *)D_800EC410.prim + 0x24);
    b0 = D_800E53E0.changed & D_800E53E0.held;
    if (b0 & 0x800) {
        Sound_PlaySE_800878D0(2);
        if (D_800B3690 < 2) {
            return D_800B3690;
        }
    } else if (b0 & 0x100) {
        Sound_PlaySE_800878D0(2);
        return 999;
    } else if (b0 & 0x1000) {
        Sound_PlaySE_800878D0(0);
        if (--D_800B3690 < 0) {
            D_800B3690 = 1;
        }
    } else if (b0 & 0x4000) {
        Sound_PlaySE_800878D0(0);
        if (++D_800B3690 >= 2) {
            D_800B3690 = 0;
        }
    }
    if (D_800B3690 == 3) {
        for (i = 0; D_800B3694_debugSceneNames[i] != 0; i++) {
        }
        i--;
        btn = D_800E53E0.changed & D_800E53E0.held;
        if (btn & 0x8000) {
            D_800B36D8--;
        } else if (btn & 0x2000) {
            D_800B36D8++;
        }
        if (D_800B36D8 < 0) {
            D_800B36D8 = 0;
        } else if (i < D_800B36D8) {
            D_800B36D8 = i;
        }
        D_800B36EC = D_800B3694_debugSceneNames[D_800B36D8];
    }
    if (D_800B3690 == 4) {
        for (i = 0; D_800B36C0_debugDemoNames[i] != 0; i++) {
        }
        i--;
        btn = D_800E53E0.changed & D_800E53E0.held;
        if (btn & 0x8000) {
            D_800B36DC--;
        } else if (btn & 0x2000) {
            D_800B36DC++;
        }
        if (D_800B36DC < 0) {
            D_800B36DC = 0;
        } else if (i < D_800B36DC) {
            D_800B36DC = i;
        }
        D_800B36F0 = D_800B36C0_debugDemoNames[D_800B36DC];
    }
    return -1;
}
