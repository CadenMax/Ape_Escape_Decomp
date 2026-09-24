#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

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

extern GfxCtx D_800EC410;
extern s32 D_8013C5A0;
extern u8 *D_8013C5B0;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_801387B0(s32 arg0, Arg *arg1) {
    u8 *prim = D_800EC410.prim;
    Rect r;
    DrawBuf *buf;
    u8 *ot;
    s16 t;
    s32 f;


    if (D_8013C5A0 != D_800EC410.unk0) {
        D_8013C5A0 = D_800EC410.unk0;
        f = D_800EC410.bufIdx;
        D_8013C5B0 = (u8 *)&((GfxCtx *)((u8 *)&D_800EC410 + f * sizeof(DrawBuf)))->buf[0].ot[0xFFF];
    }
    if (arg1->frame.w != 0) {
        func_8002B3A0(prim, &arg1->frame, 0x370, 0x40);
        addp(D_8013C5B0, prim);
        D_8013C5B0 = prim;
        prim += 0x18;
    }
    t = arg1->frame.x - 0x370;
    r.x = arg1->r0.x - t;
    t = arg1->frame.y - 0x40;
    r.y = arg1->r0.y - t;
    r.w = arg1->r0.w;
    r.h = arg1->r0.h;
    func_8002B3A0(prim, &r, arg1->u0, arg1->v0);
    addp(D_8013C5B0, prim);
    D_8013C5B0 = prim;
    prim += 0x18;
    t = arg1->frame.x - 0x370;
    r.x = arg1->r1.x - t;
    t = arg1->frame.y - 0x40;
    r.y = arg1->r1.y - t;
    r.w = arg1->r1.w;
    r.h = arg1->r1.h;
    func_8002B3A0(prim, &r, arg1->u1, arg1->v1);
    addp(D_8013C5B0, prim);
    D_8013C5B0 = prim;
    prim += 0x18;
    D_800EC410.prim = prim;
}
