#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void DebugText_Printf_8008C7D0();
extern void DebugText_SetPos_8008C4A0(s32 arg0, s32 arg1);

void DebugText_PrintfForced_8008CCDC(s32 a0, ...)
{
    s32 temp_s1;

    temp_s1 = (s16)D_800EC410_game.debugText;
    D_800EC410_game.debugText = 1;
    DebugText_Printf_8008C7D0();
    DebugText_SetPos_8008C4A0(0, 0);
    D_800EC410_game.debugText = temp_s1;
}
