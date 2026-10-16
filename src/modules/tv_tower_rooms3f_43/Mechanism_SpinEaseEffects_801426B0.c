#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern s32 D_800EC2C8_playerPosY;
extern u8 D_80144608_effectScripts[];
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);

// Called by Mechanism_SpinEaseUpdate every frame until signalled: spawns effect 0xC8 three times at x -0x1000 with random y/z; the y band depends on whether Spike is above y -0x794.
void Mechanism_SpinEaseEffects_801426B0(void) {
    SVECTOR v;
    s32 i;

    if (D_800EC2C8_playerPosY < -0x794) {
        for (i = 0; i < 3; i++) {
            v.vx = -0x1000;
            v.vy = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 - 0xD5B;
            v.vz = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 + 0x12C;
            Effect_SpawnFrom_8006974C(0xC8, &v, D_80144608_effectScripts, 0);
        }
    } else {
        for (i = 0; i < 3; i++) {
            v.vx = -0x1000;
            v.vy = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 - 0x17F;
            v.vz = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 + 0x12C;
            Effect_SpawnFrom_8006974C(0xC8, &v, D_80144608_effectScripts, 0);
        }
    }
}
