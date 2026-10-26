#include "ctx.h"
#include "ski.h"
#include "pad.h"

extern s16 D_801404F8_padState[2];
extern PadRecv D_80179BD0_padBufs[];

s32 Ski_ReadPadButtons_80123710(s32 idx) {
    idx &= 1;
    if (D_801404F8_padState[idx] != 2) {
        return 0;
    }

    return ~((D_80179BD0_padBufs[idx].btn[0] << 8) | D_80179BD0_padBufs[idx].btn[1]);
}
