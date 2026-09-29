#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8013DA9C_Sub;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    Unk8013DA9C_Sub *unk88;
    u8 pad8C[0xAE - 0x8C];
    s16 unkAE;
} Unk8013DA9C;

extern s32 func_800567D8(Unk8013DA9C *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Unk8013DA9C *, s32);

s32 func_8013DA9C(Unk8013DA9C *arg0) {
    if (func_800567D8(arg0, 0x5A, 0xB50, 0x300) != 0) {
        arg0->unk80 = 5;
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[3].unk0;
        }
        arg0->unkAE = 0;
        Obj_PlaySE_80055424(arg0, 0xB4);
        return 1;
    }
    return 0;
}
