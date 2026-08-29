#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[0x12];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x1E];
} Entry; /* size 0x38 */

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Actor;

typedef struct Globals {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Entry *unk8214;
} Globals;

extern Globals D_800EC410;

s32 func_801406A0(Actor *arg0) {
    Entry *e;

    e = &D_800EC410.unk8214[arg0->unk4];
    e->unk18 = (e->unk18 & 0xFFF0) | 2;
    arg0->unk2 = 1;
    arg0->unk6 = 0;
    arg0->unkE = e->unk0;
    arg0->unk10 = e->unk2;
    arg0->unk12 = e->unk4;
    return 0;
}
