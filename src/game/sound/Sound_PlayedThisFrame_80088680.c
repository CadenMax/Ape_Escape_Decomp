#include "ctx.h"

typedef struct Unk800BF6D0 {
    s16 type;                           // -1 = free, 0 = Sound_PlaySE, 1 = Sound_PlaySEAt (volL/volR stored)
    s16 id;                             // SE id played this tick
    s16 volL;                           // left volume of a positional play
    s16 volR;                           // right volume of a positional play
} Unk800BF6D0;

extern Unk800BF6D0 D_800BF6D0_frameSEs[];

s32 Sound_PlayedThisFrame_80088680(s16 sound) {
    s32 i;

    for (i = 0; i < 0xC; i++) {
        if (D_800BF6D0_frameSEs[i].type >= 0) {
            if (D_800BF6D0_frameSEs[i].id == sound) {
                return 1;
            }
        }
    }

    return 0;
}
