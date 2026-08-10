#include "ctx.h"

typedef struct Unk800BF730 {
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
} Unk800BF730;

extern Unk800BF730 D_800BF730;
extern void func_800A2508(s16, s16);
extern void func_800A2720(s16, s16);

s32 func_800863BC(s32 arg0, s32 arg1) {
    if (arg0 >= 0x80) {
        arg0 = 0x7F;
    }
    if (arg0 != D_800BF730.unk10) {
        D_800BF730.unk10 = arg0;
        if (D_800BF730.unk0 >= 0) {
            func_800A2720(D_800BF730.unk0, arg0);
        }
        if (D_800BF730.unk4 >= 0) {
            func_800A2720(D_800BF730.unk4, D_800BF730.unk10);
        }
    }
    if (arg1 >= 0x80) {
        arg1 = 0x7F;
    }
    if (arg1 == D_800BF730.unkE) {
        return 0;
    }
    D_800BF730.unkE = arg1;
    if (D_800BF730.unk6 < 0) {
        return 0;
    }
    func_800A2508(D_800BF730.unk6, arg1);
    return 0;
}
