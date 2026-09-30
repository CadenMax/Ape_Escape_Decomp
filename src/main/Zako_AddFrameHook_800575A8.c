#include "ctx.h"

typedef struct {
    u8 unk0[5];
    u8 unk5;
} Struct800E7860;

extern u8 D_800E7865;
extern Struct800E7860 D_800E7860;
extern s32 D_800B8DE0[2];

s32 Zako_AddFrameHook_800575A8(s32 arg0) {
    s32 i;

    if (D_800E7865 >= 2) {
        return 0;
    }
    for (i = 1; i >= 0; i--) {
        if (D_800B8DE0[i] == arg0) {
            return 2;
        }
    }
    D_800B8DE0[D_800E7860.unk5] = arg0;
    D_800E7860.unk5++;
    return 1;
}
