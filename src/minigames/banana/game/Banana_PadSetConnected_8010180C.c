#include "ctx.h"

typedef struct S_8010180C {
    u8 unk00[0x4C];
    s8 unk4C;
} S_8010180C;

void Banana_PadSetConnected_8010180C(u8 *base, s32 offset, s8 value) {
    S_8010180C *p = (S_8010180C *)(base + offset);
    p->unk4C = value;
}
