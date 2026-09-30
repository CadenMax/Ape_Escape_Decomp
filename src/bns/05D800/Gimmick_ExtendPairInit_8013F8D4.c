#include "ctx.h"

typedef struct Unk8013F8D4 {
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
} Unk8013F8D4;

s32 Gimmick_ExtendPairInit_8013F8D4(Unk8013F8D4 *arg0) {
    arg0->unkE = 0x100;
    arg0->unk10 = 0x100;
    arg0->unk14 = 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk12 = 0;
    return 0;
}
