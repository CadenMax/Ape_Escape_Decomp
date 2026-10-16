#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0[9];
} Struct24;

extern Game D_800EC410_game;

// room is unused: entrance idx is read from the loaded stage data
s32 Room_GetEntrance_80010C3C(s32 room, s32 idx, Struct24 *dst) {
    *dst = ((Struct24 *)D_800EC410_game.stageData)[idx];
    return 0;
}
