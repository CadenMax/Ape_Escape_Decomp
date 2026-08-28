#include "ctx.h"

typedef struct Struct80055480 {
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
} Struct80055480;

extern s16 func_80056C78(Struct80055480 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_80055480(Struct80055480 *arg0) {
    s16 temp;

    temp = func_80056C78(arg0, arg0->unk94, 0, arg0->unk98);
    if (temp >= (arg0->unk28 - 0x40)) {
        arg0->unk24 += arg0->unk94;
        arg0->unk2C += arg0->unk98;
    } else {
        arg0->unkE0 &= ~0x100;
    }
    arg0->unk28 = temp;
}
