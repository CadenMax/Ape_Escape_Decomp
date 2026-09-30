#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    s8 unkC;
    s8 unkD;
    s16 unkE;
    s16 unk10;
    s16 unk12;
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
    s16 unkA;
    s16 unkC;
    s16 unkE;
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
    a->unk4 = 0x80;
    a->unk5 = 0x80;
    a->unk6 = 0x80;
    a->unk8 = 0;
    a->unkA = 0;
    a->unk10 = 0x100;
    a->unk12 = 0xFF;
    a->unkC = 0;
    a->unkD = 0;
    a->unkE = 0x4000;

    func_80128098(b);
    func_80127FD8(b, 0);
    func_80128008(b, 1);
    c = &mode0;
    b->unk4 = 0x80;
    b->unk5 = 0x80;
    b->unk6 = 0x80;
    b->unk8 = 0x100;
    right.unkA = 0;
    b->unk10 = 0x40;
    b->unk12 = 0xFF;
    right.unkC = 0;
    right.unkD = 0;
    b->unkE = 0x4000;

    func_80128148(c, 0, 0, 0x80, 0);
    d = &mode1;
    func_80128148(d, 0, 0, 0x82, 0);
    f = &drawEnv;
    func_80127DF8(f, 0, 0x100, 0x140, 0x100);
    e = &dispEnv;
    func_80127EB8(e, 0, 0x100, 0x140, 0x100);
    dispEnv.unkA = 0x10;
    dispEnv.unkE = 0x100;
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
