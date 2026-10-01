#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True in rooms 0x29, 0x43 and 0x35; those rooms use the distance-scaled cone (Monkey_RoomConeAngle_80037D8C) and skip the notice animation.
s32 Monkey_InRoom29_35_43_800339AC(void) {
    s32 ret;

    ret = 0;
    if ((D_800EC410_game.room == 0x29) || (D_800EC410_game.room == 0x43) || (D_800EC410_game.room == 0x35)) {
        ret = 1;
    }
    return ret;
}
