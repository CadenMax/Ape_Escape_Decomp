#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013FB20(s32);
extern void Sound_SetLoopsAudible_80086860(s32);

s32 Pause_ResumeSounds_80072A2C(void) {
    if (D_800EC410_game.stage == 0x1B) {
        func_8013FB20(1);
    }

    Sound_SetLoopsAudible_80086860(1);
    return 0;
}
