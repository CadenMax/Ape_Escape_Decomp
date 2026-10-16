#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern s32 D_800B1CB4_ringTemplates;

extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Camera_Shake_80048A20(s32 arg0);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Ground impact at (x, z), 0x10 above the ground height under (x, y, z): ring template D_800B1CB4_ringTemplates (Effect_SpawnRings_800702E4, laid flat), Camera_Shake(1), 25 scattered effect 0x16.
void Effect_GroundImpact_8006B5D0(s16 x, s16 y, s16 z) {
    Vec8 pos;
    s16 gy;
    s32 i;

    gy = Ground_GetHeight_80043420(x, y, z) - 0x10;
    pos.vx = x;
    pos.vy = gy;
    pos.vz = z;
    Effect_SpawnRings_800702E4(&pos, &D_800B1CB4_ringTemplates, 1, 4, 0);
    Camera_Shake_80048A20(1);
    i = 0x18;
    do {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vx = x + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vy = gy + (D_800AE9D0_rand1 >> 10);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vz = z + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        Effect_Spawn_80069918(0x16, &pos);
    } while (--i >= 0);
}
