#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern void Effect_AddStreak_8006E0B4(Vec3s *pos, s32 arg1);

// Spawns one D_800BAF60_streaks streak at a scattered point (pattern 0: random height above pos; 1: random x/z, 0x80 above). Callers: Effect_UpdateStreaks_8006E220 (Spike in state 6) and Monkey_UpdateSpeed_8003B9E0 (at the monkey, velocity -dir / 16).
// vel is a velocity vector pointer (callers pass &v; Effect_AddStreak takes s16 *vel), carried here as an s32
void Effect_SpawnStreak_8006E13C(Vec3s *pos, s32 vel, s32 pattern) {
    Vec3s pt;

    switch (pattern) {
    default:
    case 0:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pt.x = pos->x;
        pt.y = pos->y - (D_800AE9D0_rand1 >> 8);
        pt.z = pos->z;
        break;
    case 1:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pt.x = pos->x + (((D_800AE9D0_rand1 >> 8) & 0x7F) - 0x3F);
        pt.y = pos->y - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pt.z = pos->z + (((D_800AE9D0_rand1 >> 8) & 0x7F) - 0x3F);
        break;
    }

    Effect_AddStreak_8006E0B4(&pt, vel);
}
