#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// // Shape filter for Collision_QuerySurface_80078CFC and Ground_RoomObjHeight_8004DF58 by Game.queryMode and colFlags & 0x8000: shapes 1/5-8 and cylinder sub-types 0x36/0x4E-0x51 count only when flagged (mode 0), or only flagged/unflagged pairs match (mode 2); mode 1 accepts all.
s32 Collision_ShapeFilter_80079A88(s32 arg0, s16 arg1) {
    u16 r;
    u16 lo;
    s32 hi;

    r = 0;
    if (D_800EC410_game.queryMode == 1) {
        return 1;
    }
    lo = arg0 & 0xFF;
    hi = arg0 & 0xF000;
    if (hi == 0x1000 || hi == 0x5000 || hi == 0x6000 || hi == 0x7000 || hi == 0x8000) {
        r = 1;
    } else if (hi == 0x3000 && ((lo >= 0x4E && lo <= 0x51) || lo == 0x36)) {
        r = 1;
    }
    if (D_800EC410_game.queryMode == 0) {
        if (r != 0 && arg1 == 0) return 0;
    } else if ((r != 0 && arg1 == 0) || (r == 0 && arg1 != 0)) {
        return 0;
    }
    return 1;
}
