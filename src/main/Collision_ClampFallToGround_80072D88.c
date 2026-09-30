#include "ctx.h"

typedef struct Struct80072D88 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct80072D88;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Collision_ClampFallToGround_80072D88(Struct80072D88 *arg0) {
    s32 var_s0;

    if (arg0->unk10 < 0x20) {
        return 0;
    }
    var_s0 = 0x20;
loop:
    if ((arg0->unk10 - var_s0) < 0) {
        return 0;
    }
    if (Ground_GetHeight_80043420(arg0->unk0 + arg0->unkC, arg0->unk4 + var_s0, arg0->unk8 + arg0->unk14) < (arg0->unk4 + var_s0)) {
        arg0->unk10 = var_s0;
        return 0;
    }
    var_s0 += 0x20;
    goto loop;
}
