#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0[9];
} Struct24;

extern Game D_800EC410_game;

s32 Room_GetEntrance_80010C3C(s32 arg0, s32 idx, Struct24 *dst) {
    *dst = ((Struct24 *)D_800EC410_game.stageData)[idx];
    return 0;
}
