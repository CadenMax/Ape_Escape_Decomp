#include "ctx.h"

typedef struct Struct80053D08Sub {
    char unk00[0x14];
    u16 unk14;
} Struct80053D08Sub;

typedef struct Struct80053D08 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x5C - 0x30];
    u16 unk5C;
    char unk5E[0x60 - 0x5E];
    s16 unk60;
    char unk62[0x2];
    s16 unk64;
    char unk66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    char unk81[0x88 - 0x81];
    Struct80053D08Sub *unk88;
    char unk8C[0x9A - 0x8C];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
    char unkA0[0x6];
    s16 unkA6;
    char unkA8[0x4];
    s16 unkAC;
    char unkAE[0xE0 - 0xAE];
    u32 unkE0;
    u8 unkE4[0x4];
} Struct80053D08;

typedef struct StructEC2A0 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0_player;
extern s32 func_8005656C(Struct80053D08 *, s32, s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_PlaySE_80055424(Struct80053D08 *, s32);
extern void func_80053CD4(Struct80053D08 *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 func_80053D08(Struct80053D08 *arg0, s32 arg1) {
    if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA6) != 0) {
        return 0;
    }
    if (arg1 != 0) {
        arg0->unk80 = 2;
        arg0->unk7F = 5;
        arg0->unk5C = arg0->unk88->unk14;
    } else {
        func_80053CD4(arg0);
        arg0->unkAC = Math_AngleXZ_80046360(D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C);
        arg0->unk60 = func_8002FC40(arg0->unkAC);
        arg0->unk64 = func_8002FB70(arg0->unkAC);
    }
    if ((((u8 *) arg0)[0xE3] & 3) == 2) {
        Obj_PlaySE_80055424(arg0, 0x6F);
    } else {
        Obj_PlaySE_80055424(arg0, 0x63);
    }
    arg0->unkE0 &= ~0x1000;
    return 1;
}
