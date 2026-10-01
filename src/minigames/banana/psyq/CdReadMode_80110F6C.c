#include "ctx.h"

typedef struct {
    u8 pad0[0x30];
    volatile s32 readMode;              // CdReadMode value; & 1 = data callback used
} CdState;

extern CdState D_80117A2C_cdReadState;

s32 CdReadMode_80110F6C(s32 mode) {
    s32 old = D_80117A2C_cdReadState.readMode;
    CdState *p = &D_80117A2C_cdReadState;

    p->readMode = mode;
    return old;
}
