#include "ctx.h"

typedef struct Entity8013ECE8 {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    char pad82[0x88 - 0x82];
    u16 *unk88;
    char pad8C[0x8F - 0x8C];
    s8 unk8F;
    char pad90[0xA0 - 0x90];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    s8 unkC8;
    char padC9[0xDC - 0xC9];
    s8 unkDC;
    char padDD[0xE0 - 0xDD];
    s32 unkE0;
} Entity8013ECE8;

extern s32 func_8013DC3C(void);
extern void func_80058658(Entity8013ECE8 *, s32);
extern void func_8013E1C4(void);
extern void func_8013DCC8(void);
extern void func_800575A8(void *);
extern void func_80051E54(Entity8013ECE8 *);

void func_8013ECE8(Entity8013ECE8 *arg0) {
    arg0->unkA0 = 0xC8;
    arg0->unkB0 = 0x88;
    arg0->unk46 = 0x280;
    arg0->unk44 = 0x12C;
    arg0->unk81 = 0x14;
    arg0->unkDC = 9;
    arg0->unkC8 = 0;
    arg0->unk8F = 0;
    arg0->unkE0 &= ~0x1000;
    arg0->unk7C = -1;
    arg0->unkE0 = (arg0->unkE0 & 0xFCFFFFFF) | 0x1000000;
    func_80058658(arg0, 0);
    arg0->unk28 = arg0->unk28 + 0x2B8;
    func_8013E1C4();
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_8013DC3C();
    func_800575A8(func_8013DCC8);
    func_80051E54(arg0);
}
