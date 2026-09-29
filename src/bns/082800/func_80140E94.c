#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    s16 unk5C;
    u8 pad5E[0x7D - 0x5E];
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    u8 unk80;
    s8 unk81;
    u8 pad82[0x88 - 0x82];
    u16 *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xAE - 0xA2];
    s16 unkAE;
    s16 unkB0;
    u8 padB2[0xC8 - 0xB2];
    s8 unkC8;
    u8 padC9[0xCD - 0xC9];
    s8 unkCD;
    u8 padCE[0xDC - 0xCE];
    s8 unkDC;
    u8 padDD[0xE0 - 0xDD];
    u32 unkE0;
} Entity;

extern void func_80058154(Entity *, s16);
extern s16 func_80056030(Entity *, s32, s32, s32);
extern void func_800585F0(Entity *, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern void func_80140DAC(Entity *);

void func_80140E94(Entity *arg0) {
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkB0 = 0x5B;
        arg0->unkA0 = 0xDC;
        arg0->unk44 = 0xDC;
        arg0->unk46 = 0x1AE;
        arg0->unkC8 = 0xD;
        arg0->unk81 = 0x1E;
        arg0->unkCD = 1;
        arg0->unkDC = 1;
        arg0->unk4A = -0x7EFF;
        arg0->unk7D = 0xA;
        arg0->unk48 = 0;
        arg0->unk7F = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk80 == 1) {
        func_800585F0(arg0, func_80056030(arg0, 0x12, 2, 0), 0, 0);
        if (arg0->unkAE == 0) {
            Obj_ApplyVelocity_80055510(arg0);
        }
    }
    func_80140DAC(arg0);
}
