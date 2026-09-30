#include "ctx.h"

typedef struct S_801084B4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} S_801084B4;

S_801084B4 *SetDefDispEnv_801084B4(S_801084B4 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    arg0->unk0 = arg1;
    arg0->unk2 = arg2;
    arg0->unk4 = arg3;
    arg0->unk8 = 0;
    arg0->unkA = 0;
    arg0->unkC = 0;
    arg0->unkE = 0;
    arg0->unk11 = 0;
    arg0->unk10 = 0;
    arg0->unk13 = 0;
    arg0->unk12 = 0;
    arg0->unk6 = arg4;
    return arg0;
}
