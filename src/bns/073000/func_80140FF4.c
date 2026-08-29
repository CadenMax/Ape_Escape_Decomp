#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 pad12[0x12];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u8 pad2A[8];
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u16 unk34;
    /* 0x36 */ u16 unk36;
} Entry;

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[0xE];
    /* 0x16 */ s16 unk16;
} Arg0;

typedef struct UnkGlobal {
    u8 pad0[0x8214];
    Entry *unk8214;
} UnkGlobal;

extern UnkGlobal D_800EC410;
extern s32 func_80092404(Arg0 *, Entry *, s32, s32);

s32 func_80140FF4(Arg0 *arg0) {
    Entry *e;
    s32 temp6;
    s32 temp8;

    e = D_800EC410.unk8214 + arg0->unk4;
    e->unk24 = e->unk0;
    e->unk26 = e->unk2;
    e->unk28 = e->unk4;
    temp6 = e->unk6;
    temp8 = e->unk8;
    e->unk32 = temp6;
    e->unk34 = temp8;
    e->unk36 = e->unkA;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    e->unk10 = func_80092404(arg0, e, temp6, temp8);
    return 0;
}
