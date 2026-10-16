#include "ctx.h"

extern s16 D_800B3918_stageFirstRoom[];

// First room id of level `idx` (D_800B3918_stageFirstRoom): 1 -> 1, 4 -> 6,
// 7 -> 19. Room id minus this gives the room's index within its level.
s16 Stage_FirstRoom_8009772C(s32 idx) {
    return D_800B3918_stageFirstRoom[idx];
}
