#include "ctx.h"

typedef struct Struct800565E4 {
    char unk00[0x60];
    s16 unk60;
    char unk62[0x2];
    s16 unk64;
    char unk66[0xA2 - 0x66];
    s16 unkA2;
} Struct800565E4;

extern void func_80030200(s16 *, s16 *);

s32 func_800565E4(Struct800565E4 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 sp10[3];
    s32 temp;

    arg0->unkA2 = (arg1 << 12) / 360;
    sp10[0] = arg3;
    sp10[1] = 0;
    sp10[2] = arg4;
    func_80030200(sp10, sp10);
    temp = (sp10[0] * arg0->unk60) + (sp10[2] * arg0->unk64);
    return arg2 < (temp / 0x1000);
}
