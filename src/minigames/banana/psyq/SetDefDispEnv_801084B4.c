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

S_801084B4 *SetDefDispEnv_801084B4(S_801084B4 *env, s16 x, s16 y, s16 w, s32 h) {
    env->unk0 = x;
    env->unk2 = y;
    env->unk4 = w;
    env->unk8 = 0;
    env->unkA = 0;
    env->unkC = 0;
    env->unkE = 0;
    env->unk11 = 0;
    env->unk10 = 0;
    env->unk13 = 0;
    env->unk12 = 0;
    env->unk6 = h;
    return env;
}
