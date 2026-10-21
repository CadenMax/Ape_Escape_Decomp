#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True for stage kinds 3, 6, 8 and room 0x46: a special monkey mode (detection always succeeds, Monkeys_Update keeps its own frame counter, simplified routing).
s32 Monkey_StageKind368OrRoom46_80033A0C(void) {
    s32 ret;

    ret = 0;

    if ((D_800EC410_game.stageKind == 3) || (D_800EC410_game.stageKind == 6) || (D_800EC410_game.stageKind == 8) || (D_800EC410_game.room == 0x46)) {
        ret = 1;
    }

    return ret;
}
