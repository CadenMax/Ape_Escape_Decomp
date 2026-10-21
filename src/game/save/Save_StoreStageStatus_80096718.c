#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD48_specterLandStatus;
extern s32 Stage_IsTimed_80097758(s32);

s32 Save_StoreStageStatus_80096718(s32 level) {
    if (Stage_IsTimed_80097758(level) != 0) {
        return 0;
    }

    if ((u32)(level - 0x18) < 6U) {
        D_800DFD48_specterLandStatus = D_800EC410_game.clearStatus;
    } else {
        D_800DFD30_stageStatus[level] = D_800EC410_game.clearStatus;
    }

    return 0;
}
