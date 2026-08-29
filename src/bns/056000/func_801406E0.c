#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0xC];
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u8 pad28[0x10];
} Entry;

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} Arg0;

typedef struct Big {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Entry *unk8214;
} Big;

extern Big D_800EC410;

s32 func_801406E0(Arg0 *arg0) {
    Entry *temp;

    temp = &D_800EC410.unk8214[arg0->unk4];
    temp->unk18 = (temp->unk18 & 0xFFF0) | 1;
    temp->unk26 = temp->unk2;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
