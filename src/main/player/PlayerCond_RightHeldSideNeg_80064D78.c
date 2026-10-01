#include "ctx.h"

typedef struct {
    u16 unk00[0x33];
    u16 unk66;
    u16 unk68[5];
    s16 unk72 : 16;
} Scratch;

s32 PlayerCond_RightHeldSideNeg_80064D78(void) {
    Scratch *p = (Scratch *)0x1F800000;
    s32 ret = 0;

    if (p->unk66 != 0) {
        ret = p->unk72 < -0xDDB;
    }
    return ret;
}
