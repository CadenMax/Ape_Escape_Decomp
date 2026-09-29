#include "ctx.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} Mat;

typedef struct {
    u8 pad0[0x10];
    Mat mat;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x60 - 0x3C];
    s32 unk60[2];
    s32 unk68[2];
    s32 unk70;
    u8 pad74[4];
    s16 unk78;
} UnkF5AE0;

typedef struct {
    u8 pad0[6];
    u16 unk6;
} Obj6;

typedef struct {
    Obj6 *unk0;
} UnkEC1D0;

typedef struct {
    u8 data[0x4078];
} GfxBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad10[0x70];
    GfxBuf buf[2];
} Gfx;

extern UnkF5AE0 D_800F5AE0_rcCar;
extern Mat D_800E7980_viewMatrix;
extern UnkEC1D0 D_800EC1D0;
extern u8 D_800E7DC0[];
extern Gfx D_800EC410;
extern s8 D_800EC392_heldGadget;

extern void func_80014AA4(s32 *, s32 *, Mat *, s32);
extern void func_8002FF70(Mat *, Mat *, Mat *);
extern void func_800161E0(UnkEC1D0 *, Mat *, u8 *);
extern void func_8001D4C8(u8 *, s32);
extern void func_8001D550(GfxBuf *, u8 *, UnkEC1D0 *);
extern void Model_Draw_80017CF4(GfxBuf *, u8 *, UnkEC1D0 *);
extern void func_8006D0A4(void);

// Draws the RC Car (D_800F5AE0_rcCar) when it is active (+0x70); called right
// after RCCar_Update.
void RCCar_Draw_80099BC0(void) {
    Mat m;
    UnkF5AE0 *p;
    UnkEC1D0 *o;
    u8 *w;
    s32 tt;

    p = &D_800F5AE0_rcCar;
    do { do { do { tt = p->unk70; } while (0); } while (0); } while (0);
    if (tt == 0) {
        return;
    }
    func_80014AA4(p->unk60, p->unk68, &m, 0);
    m.t[0] = p->mat.t[0];
    m.t[1] = p->mat.t[1];
    m.t[2] = p->mat.t[2];
    func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
    /* identical arms: the join stops cse turning o->unk0 into a %hi-based load */
    if (p) {
        o = &D_800EC1D0;
    } else {
        o = &D_800EC1D0;
    }
    w = D_800E7DC0;
    func_800161E0(o, &m, w);
    if (p->unk78 > 0) {
        s32 k = o->unk0->unk6;
        /* do{}while(0) nests are global-alloc priority dials (w > p > o) */
        do {
            func_8001D4C8(w, k);
            func_8001D550(&D_800EC410.buf[D_800EC410.bufIdx], w, o);
        } while (0);
    } else {
        Model_Draw_80017CF4(&D_800EC410.buf[D_800EC410.bufIdx], w, o);
    }
    if (D_800EC392_heldGadget != 7) {
        D_800F5AE0_rcCar.unk30 = 0;
        D_800F5AE0_rcCar.unk38 = 0;
        D_800F5AE0_rcCar.unk34 += 7;
    }
    func_8006D0A4();
}
