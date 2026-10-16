#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True in room 0x53 (AMUSEF6, stage-actor room 2). Camera_StartSlingshotAim refuses to start the aim there.
s32 StageActor_DenySlingshotAim_8005AB8C(void) {
    return D_800EC410_game.room == 0x53;
}
