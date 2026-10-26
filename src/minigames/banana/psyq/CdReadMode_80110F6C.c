#include "ctx.h"
#include "mini3_libcd.h"

extern volatile CdReadState D_80117A2C_cdReadState;

s32 CdReadMode_80110F6C(s32 mode) {
    s32 old = D_80117A2C_cdReadState.readMode;
    volatile CdReadState *p = &D_80117A2C_cdReadState;

    p->readMode = mode;
    return old;
}
