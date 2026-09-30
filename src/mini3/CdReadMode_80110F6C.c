#include "ctx.h"

typedef struct {
    u8 pad0[0x30];
    volatile s32 unk30;
} CdState;

extern CdState D_80117A2C;

s32 CdReadMode_80110F6C(s32 mode) {
    s32 old = D_80117A2C.unk30;
    CdState *p = &D_80117A2C;

    p->unk30 = mode;
    return old;
}
