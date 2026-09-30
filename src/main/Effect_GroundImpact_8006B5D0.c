#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern s32 D_800B1CB4;

extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Camera_Shake_80048A20(s32 arg0);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Ground impact at (x, y, z) snapped to the ground height: emitter D_800B1CB4, Camera_Shake(1), 25 scattered effect 0x16.
void Effect_GroundImpact_8006B5D0(s16 arg0, s16 arg1, s16 arg2) {
    Vec8 sp18;
    s16 y;
    s32 i;

    y = Ground_GetHeight_80043420(arg0, arg1, arg2) - 0x10;
    sp18.vx = arg0;
    sp18.vy = y;
    sp18.vz = arg2;
    Effect_SpawnRings_800702E4(&sp18, &D_800B1CB4, 1, 4, 0);
    Camera_Shake_80048A20(1);
    i = 0x18;
    do {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vx = arg0 + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vy = y + (D_800AE9D0_rand1 >> 10);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vz = arg2 + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        Effect_Spawn_80069918(0x16, &sp18);
    } while (--i >= 0);
}
