#include "ctx.h"

typedef struct Unk800BF6D0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk800BF6D0;

extern Unk800BF6D0 D_800BF6D0_frameSEs[];

s32 Sound_PlayedThisFrame_80088680(s16 sound) {
    s32 i;

    for (i = 0; i < 0xC; i++) {
        if (D_800BF6D0_frameSEs[i].unk0 >= 0) {
            if (D_800BF6D0_frameSEs[i].unk2 == sound) {
                return 1;
            }
        }
    }
    return 0;
}
