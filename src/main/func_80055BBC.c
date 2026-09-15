#include "ctx.h"

extern int abs(int);

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x6A];
    s16 unk96;
    u8 pad98[0x4];
    s16 unk9C;
} Actor;

s32 func_80055BBC(Actor *arg0, s16 arg1) {
    s32 diff;
    s32 magnitude;

    diff = (s16)(arg0->unk28 - arg0->unk9C);
    magnitude = abs(diff);
    if (arg1 >= magnitude) {
        arg0->unk96 = 0;
        arg0->unk28 = arg0->unk9C;
        return 1;
    }
    if (diff > 0) {
        arg0->unk96 = -arg1;
    } else {
        arg0->unk96 = arg1;
    }
    return 0;
}
