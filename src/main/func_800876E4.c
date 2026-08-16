#include "ctx.h"

typedef struct UnkStruct800BF730 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} UnkStruct800BF730;

extern UnkStruct800BF730 D_800BF730;
extern void func_800A3034(s32 arg0, s32 arg1, s32 arg2);

s32 func_800876E4(void) {
    if (D_800BF730.unk6 >= 0) {
        func_800A3034(D_800BF730.unk6, 0x5A, 0);
        D_800BF730.unk16 = -1;
    }
    return 0;
}
