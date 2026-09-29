#include "ctx.h"

typedef struct SubD {
    u8 pad0[0x14];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
} SubD;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u8 pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x88 - 0x82];
    SubD *unk88;
    u8 pad8C[2];
    u8 unk8E;
    u8 pad8F[0x94 - 0x8F];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Entity;

extern s32 D_80141154;

extern s32 func_8005830C(Entity *, s32);
extern s16 func_8005848C(Entity *, u16 *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8013D040(Entity *);
extern void func_8013D208(Entity *, s32);
extern void func_8013D1B8(Entity *);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);

void func_8013D260(Entity *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    s32 temp;

    temp = func_8005830C(arg0, 0);
    switch (temp) {
    case 0xA:
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
        if (arg0->unk81 != 0) {
            arg0->unk81--;
            if (arg0->unk81 == 0) {
                Obj_PlaySE_80055424(arg0, 0x4E);
            }
        }
        arg0->unk80 = 5;
        arg0->unk7F = 6;
        arg0->unk5C = arg0->unk88->unk18;
        func_8013D040(arg0);
        D_80141154 = 1;
        break;
    case 6:
        if (func_8005848C(arg0, &arg0->unk24, 0x2BC, arg0->unk8E) != 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 5;
            arg0->unk5C = arg0->unk88->unk14;
            D_80141154 = 1;
            func_8013D040(arg0);
        } else if (arg0->unk80 == 3) {
            arg0->unk80 = 8;
            arg0->unk7F = 7;
            arg0->unk5C = arg0->unk88->unk1C;
            func_8013D208(arg0, 0x78);
            func_800A3820(&sp18, 0, 8);
            sp18.vx = arg0->unk24 + (s16) arg0->unk60 / 6;
            sp18.vy = arg0->unk28 - 0x100;
            sp18.vz = arg0->unk2C + (s16) arg0->unk64 / 6;
            sp10 = sp18;
            Effect_Spawn_80069918(0x114, &sp10);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    default:
        if (arg0->unk80 == 3) {
            func_8013D208(arg0, 0x78);
        } else {
            func_8013D1B8(arg0);
        }
        break;
    }
}
