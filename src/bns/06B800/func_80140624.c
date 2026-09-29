#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    s16 unk5C;
    s16 unk5E;
    char pad60[0x7C - 0x60];
    u8 unk7C;
    char pad7D[0x7F - 0x7D];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x8E - 0x8C];
    u8 unk8E;
    u8 unk8F;
    char pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0x9C - 0x9A];
    s16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xAA - 0xA2];
    s16 unkAA;
    char padAC[0xB0 - 0xAC];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Entity;

extern u8 D_800E7860[];

extern void func_80140590(Entity *);
extern void func_80058154(Entity *, s16);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern u8 func_8008850C(s32, s32, void *);
extern void func_800585F0(Entity *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern void func_8014045C(Entity *);
extern void func_801404FC(Entity *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern void func_80051E54(Entity *);
extern void func_80051DEC(Entity *);

void func_80140624(Entity *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkB0 = 0x5B;
        arg0->unkA0 = 0x190;
        arg0->unk44 = 0x118;
        arg0->unk46 = 0x2BC;
        arg0->unk48 = 1;
        arg0->unk4A = -0x7EFD;
        arg0->unkC8 = 0xA;
        arg0->unkE0 &= ~0x1000;
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
        arg0->unkAA = 0;
        arg0->unk8E = 0;
        arg0->unkE0 = (arg0->unkE0 & ~0x40) | 0x40000;
        func_80140590(arg0);
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0];
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    switch (arg0->unk80) {
    case 1:
        arg0->unk5C = arg0->unk88[arg0->unk7F * 2];
        arg0->unk96 += 0xE;
        arg0->unk28 += arg0->unk96;
        if (arg0->unk9C < arg0->unk28) {
            arg0->unk8F++;
            arg0->unk28 = arg0->unk9C;
            Obj_PlaySE_80055424(arg0, 0x4D);
            if (arg0->unk8F >= 4) {
                arg0->unk80 = 2;
                arg0->unk7C = func_8008850C(0x707C, 0x1000, &arg0->unk24);
                return;
            }
            arg0->unk96 = arg0->unk96 / -3;
        }
        break;
    case 2:
        func_800585F0(arg0, 0x28, 1, 1);
        Obj_ApplyVelocity_80055510(arg0);
        func_8014045C(arg0);
        break;
    case 3:
        D_800E7860[1]--;
        func_801404FC(arg0);
        arg0->unk80 = 4;
        Obj_Countdown_800558AC(arg0, 0xF0);
        func_80051E54(arg0);
        arg0->unkC8 = 0;
        break;
    case 4:
        arg0->unk5E = 1;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80051DEC(arg0);
            arg0->unkC8 = 0xA;
            func_80140590(arg0);
        }
        break;
    }
}
