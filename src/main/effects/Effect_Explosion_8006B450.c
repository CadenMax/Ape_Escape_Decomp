#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern u8 D_800B1FFC_explosionRings[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Camera_Shake_80048A20(s32 arg0);

// Explosion at (x, y, z): effect 0x10D, a kind-0 glow (Effect_SpawnGlow_8006EDD8, radius 0x320), two ring templates from D_800B1FFC_explosionRings (Effect_SpawnRings_800702E4, the second 0x20 higher), 16 x effect 0x17, 16 scattered effect 7, Camera_Shake(1). Callers include Monkey_Explode_80036CA4, Player_SetMode_8007B3D4 (mode 1 with D_800B4E84_stageObj's hp at 0), the tank idle updates, the Specter Land / TV Tower / Final Get bosses, zako types 0x3F/0x42/0x6A/0x6B and Cryptic Relics' breakable gimmick.
void Effect_Explosion_8006B450(s16 x, s16 y, s16 z) {
    Vec8 pos;
    s32 i;

    pos.vx = x;
    pos.vy = y;
    pos.vz = z;
    Effect_Spawn_80069918(0x10D, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x320, 0);
    Effect_SpawnRings_800702E4(&pos, &D_800B1FFC_explosionRings[0], 1, 0, 0);
    pos.vy -= 0x20;
    Effect_SpawnRings_800702E4(&pos, &D_800B1FFC_explosionRings[-0x24C], 1, 0, 0);
    i = 0;
    do {
        Effect_Spawn_80069918(0x17, &pos);
        i++;
    } while (i < 0x10);
    for (i = 0; i < 0x10; i++) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vx = (x + (D_800AE9D0_rand1 >> 8)) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vy = y - (D_800AE9D0_rand1 >> 8);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vz = (z + (D_800AE9D0_rand1 >> 8)) - 0x80;
        Effect_Spawn_80069918(7, &pos);
    }
    Camera_Shake_80048A20(1);
}
