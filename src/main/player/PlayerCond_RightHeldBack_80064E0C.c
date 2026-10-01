#include "ctx.h"

typedef struct {
    u8 unk00[0x66];
    u16 unk66;
    u8 unk68[8];
    u16 unk70;
} Scratch;

s32 PlayerCond_RightHeldBack_80064E0C(void) {
    s32 ret;
    s16 v;

    ret = 0;
    if (((Scratch *)0x1F800000)->unk66 != 0) {
        v = ((Scratch *)0x1F800000)->unk70;
        ret = v < -0xDDB;
    }
    return ret;
}
