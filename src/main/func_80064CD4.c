#include "ctx.h"

typedef struct Scratch {
    u8 pad[0x5E];
    u16 unk5E;
    u16 unk60;
    u16 unk62[7];
    u16 unk70;
} Scratch;

extern s16 D_800F5224;

s32 func_80064CD4(void) {
    s32 ret;
    Scratch *p;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if ((D_800F5224 != 0) || (p->unk5E & 0x30) || ((s16)p->unk70 < 0xB50)) {
        ret = 1;
    }
    return ret;
}
