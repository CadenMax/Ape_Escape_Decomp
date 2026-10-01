#include "ctx.h"

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
} Unk800BF430;

extern Unk800BF430 D_800BF430_soundLoops[];

s16 Sound_FindLoopHandle_80088358(s16 sound) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        if (D_800BF430_soundLoops[i].unk0 == sound) {
            return D_800BF430_soundLoops[i].unk2;
        }
    }
    return -1;
}
