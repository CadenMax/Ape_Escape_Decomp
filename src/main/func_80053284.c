#include "ctx.h"

typedef struct Struct80053284 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x80 - 0x30];
    s8 unk80;
    char unk81[0x9A - 0x81];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
    char unkA0[0x6];
    s16 unkA6;
} Struct80053284;

extern s8 D_800E78AB;

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern s32 func_8005656C(Struct80053284 *, s32, s32, s32, s32);
extern void func_800555F8(Struct80053284 *, s32);
extern void Obj_PlaySE_80055424(Struct80053284 *, s32);
extern void func_8005327C(Struct80053284 *, s32);

void func_80053284(Struct80053284 *arg0) {
    if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6) != 0) {
        if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, (D_800E78AB * 0x19) + 0x271) == 0) {
            arg0->unk80 = 2;
            func_800555F8(arg0, 1);
            Obj_PlaySE_80055424(arg0, 0x61);
            func_8005327C(arg0, -0x2A);
        }
    }
}
