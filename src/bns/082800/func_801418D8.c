#include "ctx.h"

typedef struct Unk801418D8 {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk801418D8;

extern s32 D_800EC2C4;
extern s32 D_800EC2C8;
extern s32 D_800EC2CC;

s32 func_801418D8(Unk801418D8 *arg0, s32 arg1) {
    s32 ret = 0;

    if (((D_800EC2C4 - arg0->unk24) >= 0 ? (D_800EC2C4 - arg0->unk24) < arg1 : (arg0->unk24 - D_800EC2C4) < arg1) &&
        ((D_800EC2C8 - arg0->unk28) >= 0 ? (D_800EC2C8 - arg0->unk28) < arg1 : (arg0->unk28 - D_800EC2C8) < arg1) &&
        ((D_800EC2CC - arg0->unk2C) >= 0 ? (D_800EC2CC - arg0->unk2C) < arg1 : (arg0->unk2C - D_800EC2CC) < arg1)) {
        ret = 1;
    }
    return ret;
}
