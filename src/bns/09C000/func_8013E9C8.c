#include "ctx.h"

typedef struct Sub8013E9C8 {
    char pad0[0xC];
    u16 unkC;
} Sub8013E9C8;

typedef struct EntityF {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    s16 unk2C;
    char pad2E[0x46 - 0x2E];
    u16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Sub8013E9C8 *unk88;
    char pad8C[0xB4 - 0x8C];
    s32 unkB4;
} EntityF;

extern s32 func_8005830C(EntityF *arg0, s32 arg1);
extern void Obj_PlaySE_80055424(EntityF *arg0, s32 arg1);
extern s32 func_80058240(EntityF *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_8013E9C8(EntityF *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 4;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        Obj_PlaySE_80055424(arg0, 0x51);
    } else {
        arg0->unkB4 = func_80058240(arg0, 0x96, arg0->unk24,
            (s16)(arg0->unk28 - ((s16)arg0->unk46 >> 1)),
            arg0->unk2C, arg0->unk48, arg0->unk4A);
    }
}
