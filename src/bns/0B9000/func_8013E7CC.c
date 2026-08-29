#include "ctx.h"

typedef struct Actor8013E7CC {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[0x8E - 0x30];
    /* 0x8E */ u8 unk8E;
    /* 0x8F */ u8 unk8F[0x94 - 0x8F];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ u16 unk9C;
    /* 0x9E */ u8 unk9E[0xA8 - 0x9E];
    /* 0xA8 */ u16 unkA8;
} Actor8013E7CC;

extern s32 func_8005848C(Actor8013E7CC *, void *, s32, s32);

s32 func_8013E7CC(Actor8013E7CC *arg0, s32 arg1) {
    s32 temp;
    u16 val;

    if ((func_8005848C(arg0, &arg0->unk24, arg1 * 2, arg0->unk8E) << 16) != 0) {
        return 1;
    }

    val = arg0->unkA8;
    if (((s32) (s16) val >> 3) < arg1) {
        arg0->unkA8 = val + 0x32;
    }
    temp = (s32) (s16) arg0->unkA8 >> 3;
    arg0->unk24 += (arg0->unk94 * temp) >> 12;
    arg0->unk9C += (arg0->unk96 * temp) >> 12;
    arg0->unk2C += (arg0->unk98 * temp) >> 12;
    return 0;
}
