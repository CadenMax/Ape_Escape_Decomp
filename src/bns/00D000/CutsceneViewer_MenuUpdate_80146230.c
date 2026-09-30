#include "ctx.h"
#include "pad.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PolyG4;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;


extern Game D_800EC410;
extern Pad D_800E53E0;
extern s32 D_80146770;
extern s32 D_80146774;
extern u8 D_80146908[];
extern u8 D_80146910[][16];
extern void Sound_PlaySE_800878D0(s32);
extern void CutsceneViewer_DrawText_8014666C(void *, s32, s32, s32);

s32 CutsceneViewer_MenuUpdate_80146230(void) {
    u32 t;
    s32 i;
    DrawBuf *buf;
    u32 *ot;

    t = D_800E53E0.changed & D_800E53E0.held;
    if (t & 0x860) {
        Sound_PlaySE_800878D0(2);
        D_80146770 = 1;
        return 1;
    }
    if (t & 0x100) {
        return -1;
    }
    if (t & 0x1000) {
        Sound_PlaySE_800878D0(0);
        if (--D_80146774 < 0) {
            D_80146774 = 0xB;
        }
    }
    if ((D_800E53E0.changed & D_800E53E0.held) & 0x4000) {
        Sound_PlaySE_800878D0(0);
        if (++D_80146774 >= 0xC) {
            D_80146774 = 0;
        }
    }
    CutsceneViewer_DrawText_8014666C(D_80146908, 0xA0, 0x28, 0);
    for (i = 0; i < 12; i++) {
        CutsceneViewer_DrawText_8014666C(D_80146910[i], 0x6E, i * 20 + 0x46, 1);
    }
    ((PolyG4 *)D_800EC410.prim)->len = 8;
    ((PolyG4 *)D_800EC410.prim)->code = 0x38;
    ((PolyG4 *)D_800EC410.prim)->code |= 2;
    ((PolyG4 *)D_800EC410.prim)->x0 = 0x6E;
    ((PolyG4 *)D_800EC410.prim)->y0 = D_80146774 * 20 + 0x46;
    ((PolyG4 *)D_800EC410.prim)->x1 = 0x104;
    ((PolyG4 *)D_800EC410.prim)->y1 = D_80146774 * 20 + 0x46;
    ((PolyG4 *)D_800EC410.prim)->x2 = 0x6E;
    ((PolyG4 *)D_800EC410.prim)->y2 = D_80146774 * 20 + 0x56;
    ((PolyG4 *)D_800EC410.prim)->x3 = 0x104;
    ((PolyG4 *)D_800EC410.prim)->y3 = D_80146774 * 20 + 0x56;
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
    buf = (DrawBuf *)D_800EC410.db[D_800EC410.bufIdx].ot;
    ot = buf->ot;
    addPrim24(ot, D_800EC410.prim);
    D_800EC410.prim = (PolyG4 *)D_800EC410.prim + 1;
    return 0;
}
