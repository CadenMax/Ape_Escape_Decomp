#include "ctx.h"

typedef struct Actor {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    u16 *unk88;
    u8 pad8C[0x9C - 0x8C];
    s16 unk9C;
    u8 pad9E[0xA0 - 0x9E];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xCD - 0xB2];
    s8 unkCD;
    u8 padCE[0xE0 - 0xCE];
    u32 unkE0;
} Actor;

extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern void func_80055E8C(Actor *, s32);
extern void func_80055BBC(Actor *, s32);
extern void func_80056400(Actor *, s32);
extern void func_80054240(Actor *);

void func_800542E0(Actor *arg0) {
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x5A;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7EFD;
        arg0->unk46 = 0x1C;
        arg0->unkCD = 3;
        arg0->unk7F = 0;
        arg0->unk9C -= 0xC8;
        arg0->unk28 = arg0->unk9C;
        arg0->unk5C = *arg0->unk88;
        func_80055F3C(arg0, 8);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk80 == 1) {
        func_80055E8C(arg0, 8);
        func_80055BBC(arg0, 8);
        func_80056400(arg0, 0x14);
    }
    func_80054240(arg0);
}
