#include "ctx.h"

typedef struct Unk80143D80 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
} Unk80143D80;

s32 func_80143D80(Unk80143D80 *arg0) {
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    return 0;
}
