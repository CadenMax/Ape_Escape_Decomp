#include "ctx.h"

typedef struct Struct80056364 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x94 - 0x30];
    s16 unk94;
    char unk96[0x2];
    s16 unk98;
    char unk9A[0xE0 - 0x9A];
    s32 unkE0;
} Struct80056364;

extern s16 func_80056C78(Struct80056364 *arg0, s32 arg1, s32 arg2, s32 arg3);

s16 func_80056364(Struct80056364 *arg0, s16 arg1) {
    s16 temp;

    temp = func_80056C78(arg0, arg0->unk94, 0, arg0->unk98);
    if (temp >= arg0->unk28 - arg1) {
        arg0->unk28 = temp;
        arg0->unk24 += arg0->unk94;
        arg0->unk2C += arg0->unk98;
        return 1;
    }
    arg0->unkE0 &= ~0x100;
    return 0;
}
