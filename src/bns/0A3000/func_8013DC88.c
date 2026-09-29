#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    char pad30[0x5C - 0x30];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    char pad9C[0x9E - 0x9C];
    s16 unk9E;
    char padA0[0xAA - 0xA0];
    s16 unkAA;
    char padAC[0xE0 - 0xAC];
    u32 unkE0;
} Entity;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void func_8013DC88(Entity *arg0) {
    s32 temp;

    arg0->unk80 = 4;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 = arg0->unkE0 & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C) + 0x1000;
    arg0->unkAA = temp % 0x1000;
}
