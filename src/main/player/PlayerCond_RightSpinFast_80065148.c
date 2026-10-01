#include "ctx.h"

typedef struct Scratch {
    char pad0[0x5E];
    u16 unk5E;
    char pad60[0x18];
    u16 unk78;
} Scratch;

s32 PlayerCond_RightSpinFast_80065148(void) {
    Scratch *p;
    s32 ret;
    s32 val;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if (p->unk5E & 0x30) {
        val = (s16)p->unk78;
        if (val < 0) {
            val = -val;
        }
        ret = (val < 0x15) ^ 1;
    }
    return ret;
}
