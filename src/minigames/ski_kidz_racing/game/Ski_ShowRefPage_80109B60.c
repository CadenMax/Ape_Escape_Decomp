#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 r0;                              // SPRT r0
    u8 g0;                              // SPRT g0
    u8 b0;                              // SPRT b0
    u8 unk7;
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    s8 u0;                              // SPRT u0
    s8 v0;                              // SPRT v0
    s16 clut;                           // SPRT clut
    s16 w;                              // SPRT w
    s16 h;                              // SPRT h
    s16 unk14;
    s16 unk16;
} StructA;

typedef struct {
    s32 unk0[4];
} StructB;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 screenY;                        // DISPENV screen.y
    s16 unkC;
    s16 screenH;                        // DISPENV screen.h
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructC;

typedef struct {
    s32 unk0[24];
} StructD;

extern void DrawSync(s32);
extern void VSync(s32);
extern void SetDispMask(s32);
extern void Ski_ClearFrameBuffers_8011EB8C(void);
extern void *Ski_Decompress_8011E748(void *, s32);
extern s32 Ski_LoadTim_8011EC00(u32 *p, s16 ix, s16 iy, s16 cx, s16 cy);
extern void Ski_Free_8011F244(void *);
extern void SetSprt(StructA *);
extern void SetSemiTrans(StructA *, s32);
extern void SetShadeTex(StructA *, s32);
extern void SetDrawMode(StructB *, s32, s32, s32, s32);
extern void SetDefDrawEnv(StructD *, s32, s32, s32, s32);
extern void SetDefDispEnv(StructC *, s32, s32, s32, s32);
extern void PutDrawEnv(StructD *);
extern void PutDispEnv(StructC *);
extern void DrawPrim(void *);

void Ski_ShowRefPage_80109B60(s32 *pack, s16 page) {
    StructA left;
    StructA right;
    StructB mode0;
    StructB mode1;
    StructC dispEnv;
    StructD drawEnv;
    StructA *a;
    StructA *b;
    StructB *c;
    StructB *d;
    StructC *e;
    StructD *f;
    void *tim;

    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    Ski_ClearFrameBuffers_8011EB8C();
    tim = Ski_Decompress_8011E748(&pack[pack[page] / 4], 0);
    Ski_LoadTim_8011EC00(tim, 0, 0, 0, 0x100);
    DrawSync(0);
    Ski_Free_8011F244(tim);

    a = &left;
    SetSprt(a);
    SetSemiTrans(a, 0);
    SetShadeTex(a, 1);
    b = &right;
    a->r0 = 0x80;
    a->g0 = 0x80;
    a->b0 = 0x80;
    a->x0 = 0;
    a->y0 = 0;
    a->w = 0x100;
    a->h = 0xFF;
    a->u0 = 0;
    a->v0 = 0;
    a->clut = 0x4000;

    SetSprt(b);
    SetSemiTrans(b, 0);
    SetShadeTex(b, 1);
    c = &mode0;
    b->r0 = 0x80;
    b->g0 = 0x80;
    b->b0 = 0x80;
    b->x0 = 0x100;
    right.y0 = 0;
    b->w = 0x40;
    b->h = 0xFF;
    right.u0 = 0;
    right.v0 = 0;
    b->clut = 0x4000;

    SetDrawMode(c, 0, 0, 0x80, 0);
    d = &mode1;
    SetDrawMode(d, 0, 0, 0x82, 0);
    f = &drawEnv;
    SetDefDrawEnv(f, 0, 0x100, 0x140, 0x100);
    e = &dispEnv;
    SetDefDispEnv(e, 0, 0x100, 0x140, 0x100);
    dispEnv.screenY = 0x10;
    dispEnv.screenH = 0x100;
    PutDrawEnv(f);
    PutDispEnv(e);
    DrawPrim(c);
    DrawPrim(a);
    DrawPrim(d);
    DrawPrim(b);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
}
