#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x2C];
    s16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    char pad81[0x7];
    u16 *unk88;
    char pad8C[0xE];
    s16 unk9A;
    char pad9C[0x2];
    s16 unk9E;
    char padA0[0xA];
    s16 unkAA;
    char padAC[0x34];
    u32 unkE0;
} Entity;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void func_8013DCD0(Entity *arg0) {
    s32 temp;

    arg0->unk80 = 4;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 &= 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C) + 0x1000;
    arg0->unkAA = temp % 0x1000;
}
