#include "ctx.h"

typedef struct ObjB {
    /* 0x000 */ s8 pad0[0x24];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s8 pad30[0x5C - 0x30];
    /* 0x05C */ s16 unk5C;
    /* 0x05E */ s8 pad5E[0x7F - 0x5E];
    /* 0x07F */ s8 unk7F;
    /* 0x080 */ s8 unk80;
    /* 0x081 */ s8 pad81[0x88 - 0x81];
    /* 0x088 */ u16 *unk88;
    /* 0x08C */ s8 pad8C[0x9A - 0x8C];
    /* 0x09A */ s16 unk9A;
    /* 0x09C */ s8 pad9C[2];
    /* 0x09E */ s16 unk9E;
    /* 0x0A0 */ s8 padA0[0xAA - 0xA0];
    /* 0x0AA */ s16 unkAA;
    /* 0x0AC */ s8 padAC[0xE0 - 0xAC];
    /* 0x0E0 */ s32 unkE0;
} ObjB;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void func_8013DDAC(ObjB *a, ObjB *b) {
    s32 temp;

    a->unk80 = 4;
    a->unk7F = 0;
    a->unk5C = *a->unk88;
    a->unkE0 = a->unkE0 & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(a->unk9A - a->unk24, a->unk9E - a->unk2C);
    a->unkAA = (temp + 0x1000) % 0x1000;
}
