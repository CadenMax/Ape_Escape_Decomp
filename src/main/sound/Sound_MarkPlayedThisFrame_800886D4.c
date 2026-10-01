#include "ctx.h"

typedef struct Unk800886D4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk800886D4;

typedef struct Unk800886D4Arg {
    u16 unk0;
    u16 unk2;
} Unk800886D4Arg;

extern Unk800886D4 D_800BF6D0_frameSEs[12];

s32 Sound_MarkPlayedThisFrame_800886D4(s16 type, s16 sound, Unk800886D4Arg *vol) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_800BF6D0_frameSEs[i].unk0 < 0) {
            D_800BF6D0_frameSEs[i].unk0 = type;
            D_800BF6D0_frameSEs[i].unk2 = sound;
            if (type == 1) {
                D_800BF6D0_frameSEs[i].unk4 = vol->unk0;
                D_800BF6D0_frameSEs[i].unk6 = vol->unk2;
            }
            return 1;
        }
    }
    return 0;
}
