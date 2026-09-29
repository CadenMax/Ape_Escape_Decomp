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
    char unkA8[0xE3 - 0xA8];
    u8 unkE3;
} Struct80053284;

extern void Obj_PlaySE_80055424(Struct80053284 *, s32);
extern void func_800573C0(Struct80053284 *, s32, s32, s32);

void func_80052884(Struct80053284 *arg0) {
    s32 temp_v1;

    func_800573C0(arg0, 0, 0, 0);
    temp_v1 = arg0->unkE3 & 3;
    switch (temp_v1) {
    case 1:
        Obj_PlaySE_80055424(arg0, 0x60);
        break;
    case 2:
        Obj_PlaySE_80055424(arg0, 0x6A);
        break;
    default:
        Obj_PlaySE_80055424(arg0, 0x5F);
        break;
    }
    Obj_PlaySE_80055424(arg0, 0x15);
}
