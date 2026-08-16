#include "ctx.h"

typedef struct SoundEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SoundEntry;

extern SoundEntry D_800B2DC8[];
extern s16 D_800BF730[];
extern u8 D_800A630C[];

extern s32 func_80088680(s16);
extern s32 func_800886D4(s32, s16, s32);
extern s16 func_800A3238(s32, s32, s32);
extern void func_800A3800(void *, s32, s32, s32);

s32 func_800878D0(s32 arg0) {
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 temp;

    tbl = D_800BF730;
    base = D_800B2DC8;
    p = &base[arg0];
    if (tbl[p->unk0] < 0) {
        return -1;
    }
    idx = arg0;
    if (func_80088680(idx) != 0) {
        return 0;
    }
    if (func_800886D4(0, idx, 0) == 0) {
        return 0;
    }
    temp = func_800A3238(tbl[p->unk0], p->unk2, p->unk4);
    p->unk6 = temp;
    if (temp < 0) {
        func_800A3800(D_800A630C, arg0, p->unk2, p->unk4);
    }
    return p->unk6;
}
