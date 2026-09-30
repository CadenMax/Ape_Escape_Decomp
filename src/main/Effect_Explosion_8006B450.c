#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern u8 D_800B1FFC[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Camera_Shake_80048A20(s32 arg0);

// // Explosion at (x, y, z): effect 0x10D, ring func_8006EDD8 (radius 0x320), two emitters, 16 x effect 0x17, 16 scattered effect 7, Camera_Shake(1). Player_SetMode when a ridden object's hp hits 0, and tank/boss updates.
void Effect_Explosion_8006B450(s16 arg0, s16 arg1, s16 arg2) {
    Vec8 sp18;
    s32 i;

    sp18.vx = arg0;
    sp18.vy = arg1;
    sp18.vz = arg2;
    Effect_Spawn_80069918(0x10D, &sp18);
    Effect_SpawnGlow_8006EDD8(&sp18, 0, 0x320, 0);
    Effect_SpawnRings_800702E4(&sp18, &D_800B1FFC[0], 1, 0, 0);
    sp18.vy -= 0x20;
    Effect_SpawnRings_800702E4(&sp18, &D_800B1FFC[-0x24C], 1, 0, 0);
    i = 0;
    do {
        Effect_Spawn_80069918(0x17, &sp18);
        i++;
    } while (i < 0x10);
    for (i = 0; i < 0x10; i++) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vx = (arg0 + (D_800AE9D0_rand1 >> 8)) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vy = arg1 - (D_800AE9D0_rand1 >> 8);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp18.vz = (arg2 + (D_800AE9D0_rand1 >> 8)) - 0x80;
        Effect_Spawn_80069918(7, &sp18);
    }
    Camera_Shake_80048A20(1);
}
