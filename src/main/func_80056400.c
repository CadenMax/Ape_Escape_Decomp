#include "ctx.h"

typedef struct Struct80056400 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x94 - 0x30];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char unk9A[0xE0 - 0x9A];
    s32 unkE0;
} Struct80056400;

extern s16 func_80056C78(Struct80056400 *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_80056400(Struct80056400 *arg0, s16 arg1) {
    s16 temp;

    arg0->unk24 += arg0->unk94;
    arg0->unk2C += arg0->unk98;
    arg0->unk28 += arg0->unk96;
    temp = func_80056C78(arg0, 0, 0, 0) - arg1;
    if (arg0->unk28 >= temp) {
        arg0->unk28 = temp;
        return 0;
    }
    arg0->unkE0 &= ~0x100;
    return 1;
}
