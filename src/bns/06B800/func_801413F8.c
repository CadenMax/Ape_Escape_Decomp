#include "ctx.h"

typedef struct Unk801413F8 {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x4];
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x7];
    u16 *unk88;
    u8 pad8C[0xE];
    s16 unk9A;
    u8 pad9C[0x2];
    s16 unk9E;
    u8 padA0[0xA];
    s16 unkAA;
    u8 padAC[0x34];
    u32 unkE0;
} Unk801413F8;

extern s32 Math_AngleXZ_80046360(s32, s32);

void func_801413F8(Unk801413F8 *arg0) {
    s32 temp;

    arg0->unk80 = 4;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 = arg0->unkE0 & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C);
    arg0->unkAA = (temp + 0x1000) % 0x1000;
}
