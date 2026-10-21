#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// Shape filter for Collision_QuerySurface_80078CFC and Ground_RoomObjHeight_8004DF58 by Game.queryMode and colFlags & 0x8000: shapes 1/5-8 and cylinder sub-types 0x36/0x4E-0x51 count only when flagged (mode 0), or only flagged/unflagged pairs match (mode 2); mode 1 accepts all.
s32 Collision_ShapeFilter_80079A88(s32 shape, s16 flagged) {
    u16 needsFlag;
    u16 lo;
    s32 hi;

    needsFlag = 0;

    if (D_800EC410_game.queryMode == 1) {
        return 1;
    }

    lo = shape & 0xFF;
    hi = shape & 0xF000;
    if (hi == 0x1000 || hi == 0x5000 || hi == 0x6000 || hi == 0x7000 || hi == 0x8000) {
        needsFlag = 1;
    } else if (hi == 0x3000 && ((lo >= 0x4E && lo <= 0x51) || lo == 0x36)) {
        needsFlag = 1;
    }

    if (D_800EC410_game.queryMode == 0) {
        if (needsFlag != 0 && flagged == 0) return 0;
    } else if ((needsFlag != 0 && flagged == 0) || (needsFlag == 0 && flagged != 0)) {
        return 0;
    }

    return 1;
}
