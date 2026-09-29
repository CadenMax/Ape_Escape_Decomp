#include "ctx.h"

typedef struct Unk88Struct {
    char pad0[0xC];
    u16 unkC;
} Unk88Struct;

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x2C];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    char pad81[0x7];
    Unk88Struct *unk88;
    char pad8C[0xE];
    s16 unk9A;
    char pad9C[0x2];
    s16 unk9E;
    char padA0[0x6];
    s16 unkA6;
    char padA8[0x2];
    s16 unkAA;
} Entity;

extern Entity *D_80140D4C;
extern void func_80055F3C(Entity *, s32);
extern void func_8013FEF0(Entity *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);

void func_8013FF58(Entity *arg0) {
    s32 temp;

    arg0->unkA6 = D_80140D4C->unkA6 - 0x200;
    arg0->unk9A = D_80140D4C->unk9A;
    arg0->unk9E = D_80140D4C->unk9E;
    func_80055F3C(arg0, 0x28);
    func_8013FEF0(arg0);
    temp = Math_AngleXZ_80046360(arg0->unk24 - D_80140D4C->unk9A, arg0->unk2C - D_80140D4C->unk9E);
    arg0->unkAA = temp % 0x1000;
    arg0->unk80 = 2;
    arg0->unk7F = 3;
    arg0->unk5C = arg0->unk88->unkC;
    Obj_Countdown_800558AC(arg0, 0x14);
}
