#include "ctx.h"
#include "card.h"

extern CardFile D_800E1940_cardFile;

s32 CardMenu_SlotLastStage_801399FC(s32 slot) {
    s32 ret;
    s32 i;

    ret = 1;

    for (i = 0; i < 0x19; i++) {
        if (D_800E1940_cardFile.slot[slot].stageStatus[i] != 0) {
            ret = i;
        }
    }

    return ret;
}
