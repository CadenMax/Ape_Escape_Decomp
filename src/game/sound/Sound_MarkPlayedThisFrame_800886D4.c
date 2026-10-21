#include "ctx.h"

typedef struct Unk800886D4 {
    s16 type;                           // -1 = free, 0 = Sound_PlaySE, 1 = Sound_PlaySEAt (volL/volR stored)
    s16 id;                             // SE id played this tick
    s16 volL;                           // left volume of a positional play
    s16 volR;                           // right volume of a positional play
} Unk800886D4;

typedef struct Unk800886D4Arg {
    u16 volL;                           // left volume scale, 0x1000 = full
    u16 volR;                           // right volume scale
} Unk800886D4Arg;

extern Unk800886D4 D_800BF6D0_frameSEs[12];

s32 Sound_MarkPlayedThisFrame_800886D4(s16 type, s16 sound, Unk800886D4Arg *vol) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_800BF6D0_frameSEs[i].type < 0) {
            D_800BF6D0_frameSEs[i].type = type;
            D_800BF6D0_frameSEs[i].id = sound;

            if (type == 1) {
                D_800BF6D0_frameSEs[i].volL = vol->volL;
                D_800BF6D0_frameSEs[i].volR = vol->volR;
            }

            return 1;
        }
    }

    return 0;
}
