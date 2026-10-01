#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Screen_Darken_800469B0(s32 arg0);

void Transition_DrawFade_80079ED8(void) {
    Screen_Darken_800469B0((D_800EC410_game.transitionTimer * 255) / 48);
}
