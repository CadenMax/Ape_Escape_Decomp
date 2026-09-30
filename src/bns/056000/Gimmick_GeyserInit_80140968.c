#include "ctx.h"

typedef struct Struct80140968 {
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
    /* 0x14 */ s16 unk14;
} Struct80140968;

extern u16 D_800AE9D0_rand1;

s32 Gimmick_GeyserInit_80140968(Struct80140968 *arg0) {
    u16 temp;

    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk12 = -1;
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    arg0->unk14 = (s16) (((temp >> 8) & 7) * 0x1E);
    return 0;
}
