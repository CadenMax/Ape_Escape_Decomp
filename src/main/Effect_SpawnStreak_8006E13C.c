#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern void Effect_AddStreak_8006E0B4(Vec3s *pos, s32 arg1);

// // Spawns one D_800BAF60_streaks streak at a scattered point (pattern 0 or 1). Called by func_8006E220 (Spike pushed) and Monkey_UpdateSpeed_8003B9E0 (skid).
void Effect_SpawnStreak_8006E13C(Vec3s *arg0, s32 arg1, s32 arg2) {
    Vec3s sp10;

    switch (arg2) {
    default:
    case 0:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.x = arg0->x;
        sp10.y = arg0->y - (D_800AE9D0_rand1 >> 8);
        sp10.z = arg0->z;
        break;
    case 1:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.x = arg0->x + (((D_800AE9D0_rand1 >> 8) & 0x7F) - 0x3F);
        sp10.y = arg0->y - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp10.z = arg0->z + (((D_800AE9D0_rand1 >> 8) & 0x7F) - 0x3F);
        break;
    }
    Effect_AddStreak_8006E0B4(&sp10, arg1);
}
