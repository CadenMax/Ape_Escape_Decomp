#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0xA];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ u8 pad2A[0xE];
} Thing;

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
} Arg;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

extern Big D_800EC410;

extern void func_8008EDDC(Thing *, s16, s32);
extern void func_8008F3E8(Arg *, s16);

s32 func_8008E6A0(Arg *arg0) {
    Thing *e;

    e = &D_800EC410.unk8214[arg0->unk4];
    e->unk6 /= 2;
    e->unkA /= 2;
    switch (arg0->unk8) {
    case 0:
        e->unk0 -= e->unk6;
        e->unk4 += e->unkA;
        e->unk24 = e->unk0 - e->unk6;
        e->unk28 = e->unk4;
        arg0->unkE = e->unk6 * 4;
        arg0->unk10 = e->unkA + 0x600;
        break;
    case 7:
        e->unk0 -= e->unk6;
        e->unk4 += e->unkA;
        e->unk24 = e->unk0;
        e->unk28 = e->unk4 + e->unkA;
        arg0->unkE = e->unk6 + 0x600;
        arg0->unk10 = e->unkA * 4;
        break;
    case 1:
        e->unk0 += e->unk6;
        e->unk4 += e->unkA;
        e->unk24 = e->unk0 + e->unk6;
        e->unk28 = e->unk4;
        arg0->unkE = e->unk6 * 4;
        arg0->unk10 = e->unkA + 0x600;
        break;
    case 2:
        e->unk0 += e->unk6;
        e->unk4 += e->unkA;
        e->unk24 = e->unk0;
        e->unk28 = e->unk4 + e->unkA;
        arg0->unkE = e->unk6 + 0x600;
        arg0->unk10 = e->unkA * 4;
        break;
    case 4:
        e->unk0 += e->unk6;
        e->unk4 -= e->unkA;
        e->unk24 = e->unk0 + e->unk6;
        e->unk28 = e->unk4;
        arg0->unkE = e->unk6 * 4;
        arg0->unk10 = e->unkA + 0x600;
        break;
    case 3:
        e->unk0 += e->unk6;
        e->unk4 -= e->unkA;
        e->unk24 = e->unk0;
        e->unk28 = e->unk4 - e->unkA;
        arg0->unkE = e->unk6 + 0x600;
        arg0->unk10 = e->unkA * 4;
        break;
    case 5:
        e->unk0 -= e->unk6;
        e->unk4 -= e->unkA;
        e->unk24 = e->unk0 - e->unk6;
        e->unk28 = e->unk4;
        arg0->unkE = e->unk6 * 4;
        arg0->unk10 = e->unkA + 0x600;
        break;
    case 6:
        e->unk0 -= e->unk6;
        e->unk4 -= e->unkA;
        e->unk24 = e->unk0;
        e->unk28 = e->unk4 - e->unkA;
        arg0->unkE = e->unk6 + 0x600;
        arg0->unk10 = e->unkA * 4;
        break;
    }
    e->unk26 = e->unk2;
    if (arg0->unk0 == 1) {
        if (arg0->unkC != 0) {
            e->unk18 |= 0x8000;
            arg0->unk2 = 0;
            arg0->unk6 = 0x400;
            func_8008F3E8(arg0, e->unkE);
        } else {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
    } else {
        func_8008EDDC(e, arg0->unk8, 2);
        arg0->unk2 = 1;
        arg0->unk6 = 0x400;
        func_8008F3E8(arg0, e->unkE);
    }
    return 0;
}
