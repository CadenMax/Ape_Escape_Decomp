#include "ctx.h"

typedef struct SubThing {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
} SubThing;

typedef struct Thing {
    SubThing unk0;
    SubThing unkC;
} Thing;

typedef struct Actor {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x18];
    s16 unk44;
    s16 unk46;
    u8 pad48[0x2C];
    SubThing *unk74;
    SubThing *unk78;
    s8 unk7C;
    s8 unk7D;
    u8 pad7E[2];
    s8 unk80;
    s8 unk81;
    u8 pad82[0xD];
    s8 unk8F;
    u8 pad90[0x10];
    s16 unkA0;
    u8 padA2[0xE];
    s16 unkB0;
    u8 padB2[0x16];
    s8 unkC8;
    u8 padC9[4];
    s8 unkCD;
    u8 padCE[0xE];
    s8 unkDC;
    s8 unkDD;
    s8 unkDE;
    u8 padDF[1];
    u32 unkE0;
} Actor;

extern u8 D_800E7860[];
extern s32 D_80144650;
extern Thing D_80144658[];

extern void func_8013EEDC();
extern void func_80051E54(Actor *);

void func_8013FBDC(Actor *a) {
    SubThing *p;

    a->unkA0 = 0x12C;
    a->unkB0 = 0x5B;
    a->unk44 = 0xE6;
    a->unk46 = 0x190;
    a->unkCD = 4;
    a->unk7D = 7;
    a->unkDC = 6;
    a->unk7C = -1;
    a->unkE0 &= 0xFCFFFFFF;
    a->unkE0 |= 0x1000000;
    a->unkE0 |= 0x200000;
    a->unkC8 = 0;
    a->unkDD = 1;
    a->unkE0 &= ~0x1000;
    a->unk81 = 0x14;
    a->unkE0 |= 0x2000;

    p = &D_80144658[D_800E7860[1]].unk0;
    a->unk74 = p;
    p->unk8 = 7;
    a->unk74->unkA = 0x5D;

    p = &D_80144658[D_800E7860[1]].unkC;
    a->unk78 = p;
    p->unk8 = 7;
    a->unk78->unkA = 0x5E;

    func_8013EEDC();

    a->unk80 = 1;
    a->unkDE = 0;
    a->unk8F = 0;
    a->unk28 -= 0xBB8;
    func_80051E54(a);
    D_80144650 = 0;
    D_800E7860[1]++;
}
