#include "ctx.h"
#include "game.h"

typedef struct {
    char pad[0x20];
    s16 unk20;
    char pad2[2];
    char unk24;
} Struct_800B8D80;

extern Struct_800B8D80 D_800B8D80_eventCam;
extern Game D_800EC410_game;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);

void EventCam_EndSequence_8004D714(void) {
    D_800B8D80_eventCam.unk24 = 0;
    D_800B8D80_eventCam.unk20 = 0;
    Game_Transition_8005D130(0x19, D_800EC410_game.room, D_800EC410_game.entrance);
}
