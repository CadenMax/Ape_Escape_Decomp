#include "ctx.h"

typedef struct {
    u8 pad[0x8148];
    s32 unk8148;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

void func_8005DD74(s16 arg0) {
    D_800EC410.unk8148 += arg0 * 0x3C;
}
