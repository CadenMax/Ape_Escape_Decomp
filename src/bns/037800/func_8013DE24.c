#include "ctx.h"

extern int abs(int);

typedef struct {
    u8 pad0[0x28];
    u16 unk28;
    u8 pad2A[0x6C];
    s16 unk96;
} Actor;

void func_8013DE24(Actor *arg0, s16 arg1, s16 arg2) {
    s32 diff;
    s32 magnitude;

    arg1 -= arg0->unk28;
    diff = arg1;
    magnitude = abs(diff);
    if (arg2 < magnitude) {
        arg0->unk96 = arg2;
        if (diff <= 0) {
            arg0->unk96 = -arg2;
        }
    } else {
        arg0->unk96 = arg1;
    }
}
