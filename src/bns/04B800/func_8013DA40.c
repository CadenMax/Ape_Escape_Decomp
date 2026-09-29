#include "ctx.h"

typedef struct Actor {
    u8 pad00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x44 - 0x2E];
    s16 unk44;
    s16 unk46;
    u8 pad48[0x5C - 0x48];
    s16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    s32 unk74;
    s32 unk78;
    u8 pad7C[3];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    u8 pad82[0x88 - 0x82];
    u16 *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xBE - 0xB2];
    s16 unkBE;
    u8 padC0[0xCB - 0xC0];
    s8 unkCB;
    u8 padCC[0xE0 - 0xCC];
    u32 unkE0;
} Actor;

typedef struct Thing {
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad0C[0x20 - 0x0C];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Thing;

typedef struct Thing2 {
    s16 x;
    s16 y;
    s16 z;
} Thing2;

extern Thing D_80140B80;
extern Thing2 D_80140BB8;
extern s32 D_80140BC0;

extern void func_80058658(Actor *, s32);
extern void func_8005868C(Actor *, s32);
extern s32 func_80057160(Actor *, s32, s32);
extern void Collision_Set_80071EA4(s32, Thing *, Actor *);
extern void func_8007CDE8(Thing2 *);
extern void func_80056BE4(s32, s32, s32);

void func_8013DA40(Actor *arg0) {
    arg0->unkA0 = 0x258;
    arg0->unk44 = 0x1F4;
    arg0->unk46 = 0x44C;
    arg0->unkB0 = 0xB;
    arg0->unk81 = 0xA;
    arg0->unkE0 = (arg0->unkE0 & ~0x1000) | 0x200;
    func_80058658(arg0, 0);
    func_8005868C(arg0, 1);
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 |= 0x2000;
    arg0->unk74 = func_80057160(arg0, 3, 0x2A);
    arg0->unk78 = func_80057160(arg0, 3, 0x2D);
    arg0->unkE0 = (arg0->unkE0 & 0xFF3FFFFF) | 0x400000;
    arg0->unkBE = arg0->unk28;
    D_80140B80.unk20 = 0x96;
    D_80140B80.unk22 = 0x12C;
    D_80140B80.unk24 = 0;
    D_80140B80.unk26 = -0x7EFD;
    D_80140BB8.x = arg0->unk24;
    D_80140B80.vx = D_80140BB8.x;
    D_80140BB8.y = arg0->unk28 - 0x4B0;
    D_80140B80.vy = D_80140BB8.y;
    D_80140BB8.z = arg0->unk2C;
    D_80140B80.vz = D_80140BB8.z;
    Collision_Set_80071EA4(4, &D_80140B80, arg0);
    func_8007CDE8(&D_80140BB8);
    func_80056BE4(0x1B, 0, arg0->unkCB);
    D_80140BC0 = 1;
}
