#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD48;
extern s32 Stage_IsTimed_80097758(s32);

s32 Save_StoreLevelStatus_80096718(s32 arg0) {
    if (Stage_IsTimed_80097758(arg0) != 0) {
        return 0;
    }
    if ((u32)(arg0 - 0x18) < 6U) {
        D_800DFD48 = D_800EC410_game.clearStatus;
    } else {
        D_800DFD30_levelStatus[arg0] = D_800EC410_game.clearStatus;
    }
    return 0;
}
