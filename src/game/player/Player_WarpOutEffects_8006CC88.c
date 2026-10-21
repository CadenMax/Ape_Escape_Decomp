#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern s16 D_800EC3A0_playerFlyTimer;
extern Vec8 D_800B4E48_playerBodyPoint;
extern s32 D_800B1B6C_tiltedRingsTemplate;
extern s32 D_800B1B18_lateRingsTemplate;
extern s32 D_800B1D08_ringTemplate1;
extern s32 D_800B1A70_warpOutColumn; // the same template as D_800B1A1C_captureEndColumn[1] (0x54 bytes each)
extern s32 D_800EC300_playerDir;

extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void Sound_PlaySE_800878D0(s32 arg0);

// Warp-out effects for player mode 13 (leaving the stage), keyed on the mode timer D_800EC3A0_playerFlyTimer (flyWarpTimer): effect 0x112 at 0 and 4, rings, glow and SE 0xC at 1, 40 x effect 0x29, the column ring D_800B1A70_warpOutColumn and SE 10 at 7.
void Player_WarpOutEffects_8006CC88(void) {
    Vec8 v;
    s32 t;
    s32 i;
    Vec8 *p;

    t = D_800EC3A0_playerFlyTimer;
    p = &D_800B4E48_playerBodyPoint;

    if (t < 8 && (t & 3) == 0) {
        Effect_Spawn_80069918(0x112, p);
    }

    if (t == 1) {
        for (i = 0; i < 4; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vz = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(p, &D_800B1B6C_tiltedRingsTemplate, 1, i * 2, &v);
        }

        Effect_SpawnGlow_8006EDD8(p, 1, 0xE0, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1B18_lateRingsTemplate, 2, 4, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1D08_ringTemplate1, 1, 0, &D_800EC300_playerDir);
        Sound_PlaySE_800878D0(0xC);
    }

    if (t == 7) {
        for (i = 0; i < 40; i++) {
            Effect_Spawn_80069918(0x29, p);
        }

        Effect_SpawnRings_800702E4(p, &D_800B1A70_warpOutColumn, 1, 0, 0);
        Sound_PlaySE_800878D0(10);
    }
}
