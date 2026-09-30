#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

s32 StageActor_RoomId_8005AB20(void) {
    u16 v = D_800EC410_game.room;

    if (v == 0x44) {
        return 1;
    }
    if (v == 0x53) {
        return 2;
    }
    if (v == 0x56) {
        return 3;
    }
    if (v == 0x46) {
        return 4;
    }
    if (v == 0x57) {
        return 5;
    }
    return 0;
}
