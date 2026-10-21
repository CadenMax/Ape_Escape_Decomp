#include "ctx.h"

typedef struct Struct800BF6D0 {
    s16 type;                           // -1 = free, 0 = Sound_PlaySE, 1 = Sound_PlaySEAt (volL/volR stored)
    s16 id;                             // SE id played this tick
    s32 unk4;
} Struct800BF6D0;

extern Struct800BF6D0 D_800BF6D0_frameSEs[12];

s32 Sound_ClearFrameSE_80088650(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        D_800BF6D0_frameSEs[i].type = -1;
        D_800BF6D0_frameSEs[i].id = 0;
    }

    return 0;
}
