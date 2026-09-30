#include "ctx.h"
#include "camera.h"
#include "game.h"

extern EventCam D_800B8D80_eventCam;
extern Game D_800EC410_game;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);

void EventCam_EndSequence_8004D714(void) {
    D_800B8D80_eventCam.seqLeft = 0;
    D_800B8D80_eventCam.framesLeft = 0;
    Game_Transition_8005D130(0x19, D_800EC410_game.room, D_800EC410_game.entrance);
}
