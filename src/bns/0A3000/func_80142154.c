#include "ctx.h"

typedef struct Entry {
    char unk0[0x8];
    u16 unk8;
    char unkA[0x4];
    s16 unkE;
    char unk10[0x8];
    u16 unk18;
    char unk1A[0x1A];
    u16 unk34;
    char unk36[0x2];
} Entry;

typedef struct Sub {
    char unk0[0x16];
    s16 unk16;
    char unk18[0x8];
} Sub;

typedef struct Arg {
    char unk0[0x2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    char unk8[0xC];
    s16 unk14;
} Arg;

extern u8 D_800EC410[];
extern Sub *D_800B4E24;

s32 func_80142154(Arg *arg0) {
    Entry *e;
    s16 idx;
    u8 *base;

    base = D_800EC410;
    e = &(*(Entry **)(base + 0x8214))[arg0->unk4];
    e->unk34 = e->unk8;
    arg0->unk6 = 0;
    if (arg0->unk14 != 0) {
        idx = e->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        e->unk18 |= 0x8000;
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
