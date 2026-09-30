#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect r0;
    Rect r1;
    s16 u1, v1;
    s16 u0, v0;
    Rect frame;
} Arg;

extern Game D_800EC410_game;
extern s32 D_8013C5A0_copyVramFrame;
extern u8 *D_8013C5B0_copyVramOt;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Cutscene_CmdCopyVramRects_801387B0(s32 arg0, Arg *arg1) {
    u8 *prim = D_800EC410_game.prim;
    Rect r;
    u8 *ot;
    s16 t;
    s32 f;


    if (D_8013C5A0_copyVramFrame != D_800EC410_game.frame) {
        D_8013C5A0_copyVramFrame = D_800EC410_game.frame;
        f = D_800EC410_game.bufIdx;
        D_8013C5B0_copyVramOt = (u8 *)&D_800EC410_game.db[f].ot[0xFFF];
    }
    if (arg1->frame.w != 0) {
        func_8002B3A0(prim, &arg1->frame, 0x370, 0x40);
        addp(D_8013C5B0_copyVramOt, prim);
        D_8013C5B0_copyVramOt = prim;
        prim += 0x18;
    }
    t = arg1->frame.x - 0x370;
    r.x = arg1->r0.x - t;
    t = arg1->frame.y - 0x40;
    r.y = arg1->r0.y - t;
    r.w = arg1->r0.w;
    r.h = arg1->r0.h;
    func_8002B3A0(prim, &r, arg1->u0, arg1->v0);
    addp(D_8013C5B0_copyVramOt, prim);
    D_8013C5B0_copyVramOt = prim;
    prim += 0x18;
    t = arg1->frame.x - 0x370;
    r.x = arg1->r1.x - t;
    t = arg1->frame.y - 0x40;
    r.y = arg1->r1.y - t;
    r.w = arg1->r1.w;
    r.h = arg1->r1.h;
    func_8002B3A0(prim, &r, arg1->u1, arg1->v1);
    addp(D_8013C5B0_copyVramOt, prim);
    D_8013C5B0_copyVramOt = prim;
    prim += 0x18;
    D_800EC410_game.prim = prim;
}
