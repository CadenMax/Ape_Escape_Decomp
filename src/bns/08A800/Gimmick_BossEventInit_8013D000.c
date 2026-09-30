#include "ctx.h"

typedef struct Unk8013D000 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
} Unk8013D000;

s32 Gimmick_BossEventInit_8013D000(Unk8013D000 *arg0) {
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    return 0;
}
