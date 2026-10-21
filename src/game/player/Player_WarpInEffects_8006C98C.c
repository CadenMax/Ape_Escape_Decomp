#include "ctx.h"
#include "player.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u16 D_800AE9D0_rand1;
extern Player D_800EC2A0_player;
extern Vec8 D_800BAE20_warpInBoltPos;
extern Vec8 D_800B4E48_playerBodyPoint;
extern s32 D_800B1B6C_tiltedRingsTemplate;
extern s32 D_800B1B18_lateRingsTemplate;
extern s32 D_800B1D08_ringTemplate1;
extern s32 D_800EC300_playerDir;

extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void Sound_PlaySE_800878D0(s32 arg0);
extern void Effect_SpawnZigzag_80070BD0(void *arg0, u8 arg1, s32 arg2, s32 arg3);

// Warp-in effects for player mode 12 (arriving in a stage room, dropped from 0x200 above), keyed on flyWarpTimer: zigzags (and effect 0x112 every 4th frame) at 17-29, SE 8 + 9 at 29, rings at 20, glow + ring at 18 and at 10 (with SE 0xC), 40 x effect 0x29 and SE 0xB at 6, SE 10 at 1.
void Player_WarpInEffects_8006C98C(void) {
    Vec8 v;
    s32 t;
    s32 i;
    Vec8 *p;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    t = D_800EC2A0_player.flyWarpTimer;
    D_800BAE20_warpInBoltPos.vx = D_800EC2A0_player.posX + ((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    D_800BAE20_warpInBoltPos.vy = D_800EC2A0_player.posY - ((D_800AE9D0_rand1 >> 11) + 0x60);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    D_800BAE20_warpInBoltPos.vz = D_800EC2A0_player.posZ + ((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
    p = &D_800B4E48_playerBodyPoint;

    if (t == 29) {
        Sound_PlaySE_800878D0(8);
        Sound_PlaySE_800878D0(9);
    }

    if (t >= 17 && t <= 29) {
        for (i = 0; i < 2; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Effect_SpawnZigzag_80070BD0(&D_800BAE20_warpInBoltPos, 0, 0x101, ((D_800AE9D0_rand1 >> 4) & 0xFF0) + 0x400);
        }

        if ((t & 3) == 0) {
            Effect_Spawn_80069918(0x112, p);
        }
    }

    if (t == 20) {
        for (i = 0; i < 3; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vz = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(p, &D_800B1B6C_tiltedRingsTemplate, 1, i * 2, &v);
        }
    }

    if (t == 18) {
        Effect_SpawnGlow_8006EDD8(p, 1, -230, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1D08_ringTemplate1, 1, 0, &D_800EC300_playerDir);
    }

    if (t == 10) {
        Effect_SpawnGlow_8006EDD8(p, 1, 0xF0, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1B18_lateRingsTemplate, 1, 4, 0);
        Sound_PlaySE_800878D0(0xC);
    }

    if (t == 6) {
        for (i = 0; i < 40; i++) {
            Effect_Spawn_80069918(0x29, p);
        }

        Sound_PlaySE_800878D0(0xB);
    }

    if (t == 1) {
        Sound_PlaySE_800878D0(10);
    }
}
