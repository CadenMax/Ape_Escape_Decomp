#include "ctx.h"

typedef struct Sub88 {
    char pad0[0x28];
    u16 unk28;
} Sub88;

typedef struct Entity {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    s32 unk78;
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    char pad82[0x88 - 0x82];
    Sub88 *unk88;
    u16 unk8C;
    char pad8E[0xA0 - 0x8E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    s8 unkC8;
    char padC9[0xCD - 0xC9];
    s8 unkCD;
    char padCE[0xDC - 0xCE];
    s8 unkDC;
    s8 unkDD;
    char padDE[0xE0 - 0xDE];
    s32 unkE0;
} Entity;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_80051E54(Entity *);

void func_8013F3D0(Entity *arg0) {
    arg0->unkA0 = 0xE6;
    arg0->unkB0 = 0x5B;
    arg0->unk44 = 0x118;
    arg0->unk46 = 0x1E0;
    arg0->unkCD = 4;
    arg0->unkDC = 6;
    arg0->unk7D = 7;
    arg0->unkDD = 1;
    arg0->unkE0 = (arg0->unkE0 & 0xFCFFFFFF) | 0x1000000;
    arg0->unkE0 |= 0x200000;
    arg0->unkC8 = 0;
    arg0->unkE0 &= ~0x1000;
    arg0->unk81 = 0x14;
    arg0->unkE0 |= 0x2000;
    arg0->unk74 = func_80057160(arg0, 0x11, 0xD7);
    arg0->unk78 = func_80057160(arg0, 0x11, 0xD9);
    if (arg0->unk8C != 0) {
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
    }
    arg0->unk7C = -1;
    arg0->unk80 = 8;
    arg0->unk7F = 0xA;
    arg0->unk28 = arg0->unk28 - 0xBB8;
    arg0->unk5C = arg0->unk88->unk28;
    func_80051E54(arg0);
}
