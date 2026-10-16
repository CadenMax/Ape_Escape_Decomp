#include "ctx.h"

extern s16 D_800B3918_levelFirstRoom[];

// First room id of level `idx` (D_800B3918_levelFirstRoom): 1 -> 1, 4 -> 6,
// 7 -> 19. Room id minus this gives the room's index within its level.
s16 Level_FirstRoom_8009772C(s32 idx) {
    return D_800B3918_levelFirstRoom[idx];
}
