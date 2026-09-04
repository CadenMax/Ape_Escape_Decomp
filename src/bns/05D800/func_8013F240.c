#include "ctx.h"

typedef struct Sub38 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 pad[0x14];
} Sub38;

typedef struct Sub20 {
    s8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
} Sub20;

typedef struct MyActor {
    s8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} MyActor;

typedef struct Vec6 {
    s16 x;
    s16 y;
    s16 z;
    s16 a;
    s16 b;
    s16 c;
} Vec6;

extern u8 D_800EC410[];
extern Sub20 *D_800B4E24;
extern s32 D_800EC2CC;
extern void func_80087C0C(s32, s32, s32, Sub38 *);
extern void func_80091E04(s32, Vec6 *, s32);

s32 func_8013F240(MyActor *arg0, s32 arg1) {
    Vec6 sp10;
    u8 *p;
    Sub38 *base;
    Sub38 *sp;
    Sub38 *ap;
    s32 var;

    p = D_800EC410;
    base = *(Sub38 **)(p + 0x8214);
    sp = &base[arg0->unk4];
    ap = &base[arg0->unkA];
    sp->unk0 += ap->unk0 - arg0->unkC;
    sp->unk2 += ap->unk2 - arg0->unkE;
    sp->unk4 += ap->unk4 - arg0->unk10;
    if (sp->unkE >= 0) {
        D_800B4E24[sp->unkE].unk10 += ap->unk0 - arg0->unkC;
        D_800B4E24[sp->unkE].unk12 += ap->unk2 - arg0->unkE;
        D_800B4E24[sp->unkE].unk14 += ap->unk4 - arg0->unk10;
    }
    func_80087C0C(0xB2, arg0->unk14, 0x1000, sp);
    var = 3;
    if (sp->unk4 < D_800EC2CC) {
        var = 2;
    }
    sp10.x = sp->unk0;
    sp10.y = sp->unk2 + sp->unk8;
    sp10.z = sp->unk4;
    sp10.a = sp->unk6 + 0x60;
    sp10.b = sp->unk8 * 2;
    sp10.c = sp->unkA + 0x60;
    func_80091E04(var, &sp10, 0x80);
    return 0;
}
