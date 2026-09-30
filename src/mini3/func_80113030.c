#include "ctx.h"

typedef struct S_80113030 {
    u8 unk0[0xE3];
    u8 unkE3;
    u8 unkE4[5];
    u8 unkE9;
    u8 pad[2];
    u8 *unkEC;
} S_80113030;

// Psy-Q LIBPAD _padGetActSize (0.93 op match to main/mini1/mini2).
u8 *func_80113030(S_80113030 *arg0) {
    s32 a;
    s32 b;

    a = ((arg0->unkE3 + 1) >> 1) * 4;
    b = (((arg0->unkE9 * 5) + 3) & 0xFFC) + 4;
    return (u8 *)(a + b + (s32)arg0->unkEC);
}
