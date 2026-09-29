#include "ctx.h"

typedef struct UnkStruct800E6A20 {
    u8 unk0[0xCF];
    s8 unkCF;
    u8 unkD0[0x14];
} UnkStruct800E6A20;

extern s8 D_800E7870[];
extern UnkStruct800E6A20 D_800E6A20_zako[];

void func_80052CC0(s16 arg0, s8 arg1) {
    s32 idx;

    idx = D_800E7870[arg0];
    if (idx != -1) {
        D_800E6A20_zako[idx].unkCF = arg1;
    }
}
