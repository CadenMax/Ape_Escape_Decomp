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

extern void func_801251F4(s32);
extern void func_8012C4F8(s32);
extern void func_8012515C(s32);
extern void Ski_ClearFrameBuffers_8011EB8C(void);
extern void *Ski_Decompress_8011E748(void *, s32);
extern void Ski_LoadTim_8011EC00(void *, s32, s32, s32, s32);
extern void Ski_Free_8011F244(void *);
extern void func_80128098(StructA *);
extern void func_80127FD8(StructA *, s32);
extern void func_80128008(StructA *, s32);
extern void func_80128148(StructB *, s32, s32, s32, s32);
extern void func_80127DF8(StructD *, s32, s32, s32, s32);
extern void func_80127EB8(StructC *, s32, s32, s32, s32);
extern void func_80125858(StructD *);
extern void func_80125A24(StructC *);
extern void func_8012578C(void *);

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

    func_801251F4(0);
    func_8012C4F8(0);
    func_8012515C(0);
    Ski_ClearFrameBuffers_8011EB8C();
    tim = Ski_Decompress_8011E748(&pack[pack[page] / 4], 0);
    Ski_LoadTim_8011EC00(tim, 0, 0, 0, 0x100);
    func_801251F4(0);
    Ski_Free_8011F244(tim);

    a = &left;
    func_80128098(a);
    func_80127FD8(a, 0);
    func_80128008(a, 1);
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

    func_80128098(b);
    func_80127FD8(b, 0);
    func_80128008(b, 1);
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

    func_80128148(c, 0, 0, 0x80, 0);
    d = &mode1;
    func_80128148(d, 0, 0, 0x82, 0);
    f = &drawEnv;
    func_80127DF8(f, 0, 0x100, 0x140, 0x100);
    e = &dispEnv;
    func_80127EB8(e, 0, 0x100, 0x140, 0x100);
    dispEnv.screenY = 0x10;
    dispEnv.screenH = 0x100;
    func_80125858(f);
    func_80125A24(e);
    func_8012578C(c);
    func_8012578C(a);
    func_8012578C(d);
    func_8012578C(b);
    func_801251F4(0);
    func_8012C4F8(0);
    func_8012515C(1);
}
