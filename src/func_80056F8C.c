#include "ctx.h"

typedef struct Struct80057084 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0xA4 - 0x30];
    s16 unkA4;
} Struct80057084;

extern s32 D_800EC2C4;
extern s32 D_800EC2CC;

s32 func_80056F8C(Struct80057084 *arg0, s32 arg1) {
    s32 d;
    s32 ret;

    ret = 0;
    d = D_800EC2C4 - arg0->unk24;
    if (d < 0) {
        goto neg1;
    }
    if (d < arg1) {
        goto check2;
    }
    return ret;
neg1:
    if ((arg0->unk24 - D_800EC2C4) < arg1) {
        goto check2;
    }
    goto out;
check2:
    d = D_800EC2CC - arg0->unk2C;
    if (d < 0) {
        goto neg2;
    }
    if (d < arg1) {
        goto set;
    }
    goto out;
neg2:
    if ((arg0->unk2C - D_800EC2CC) < arg1) {
        goto set;
    }
    goto out;
set:
    ret = 1;
out:
    return ret;
}
