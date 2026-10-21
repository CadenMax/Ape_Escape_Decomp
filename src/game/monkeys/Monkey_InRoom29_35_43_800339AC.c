#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True in rooms 0x29, 0x43 and 0x35. There the callers use Monkey_RoomConeAngle_80037D8C instead of Monkey_AvoidConeAngle,
// go straight to Monkey_DecideAlert instead of Monkey_StartNotice (action 7) on spotting the target, and MonkeyAct_MoveAlert
// calms down after one lost-sight check instead of Monkey_LostSightLimit.
s32 Monkey_InRoom29_35_43_800339AC(void) {
    s32 ret;

    ret = 0;

    if ((D_800EC410_game.room == 0x29) || (D_800EC410_game.room == 0x43) || (D_800EC410_game.room == 0x35)) {
        ret = 1;
    }

    return ret;
}
