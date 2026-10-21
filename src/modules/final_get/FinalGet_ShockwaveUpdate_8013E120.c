#include "ctx.h"
#include "finalget.h"

extern FinalGetShockwave D_801427A0_shockwave[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80141F88_effectScripts[];
extern u8 D_80141FB0_shockwaveLandRing[];
extern u8 D_80142004_shockwaveRings[];
extern FinalGetBoss D_80142338_boss;

extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnGlow_8006EDD8(FinalGetXYZ *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnRings_800702E4(FinalGetXYZ *, void *, s32, s32, s32);
extern void FinalGet_ChunksBurst_8013D364(FinalGetXYZ *);
extern void FinalGet_EffectBurst_8013DFB0(FinalGetXYZ *);
extern void Sound_PlaySE_800878D0(s32);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void Effect_DrawTexturedSphere_8006E614(FinalGetXYZ *, s32, s32, s32);
extern void FinalGet_AddHitSphere_8013D1FC(FinalGetShockwave *, void *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, FinalGetXYZ *);
extern void Effect_SpawnZigzag_80070BD0(FinalGetXYZ *, s32, s32, s32);
extern void FinalGet_RumbleFaint_8013D8C4(void);

void FinalGet_ShockwaveUpdate_8013E120(void) {
    SVECTOR v;
    FinalGetShockwave *e;
    s32 i, k, s;

    i = 0;
    e = D_801427A0_shockwave;
    for (; i >= 0; i--, e++) {
        if (e->state == 0) {
            continue;
        }

        switch (e->state) {
        case 1:
            e->pos.vx += e->vx / 32;
            e->pos.vy += e->vy / 32;
            e->pos.vz += e->vz / 32;
            v.vx = e->pos.vx + e->vx / 16;
            v.vy = e->pos.vy + e->vy / 16;
            v.vz = e->pos.vz + e->vz / 16;

            for (k = 3; k >= 0; k--) {
                Effect_SpawnFrom_8006974C(0xC8, &v, D_80141F88_effectScripts, 0);
            }

            e->timer++;

            if (e->pos.vy >= -0xA00) {
                e->pos.vy = -0xA80;
                e->state = 2;
                e->timer = 0x41;
                Effect_SpawnGlow_8006EDD8(&e->pos, 1, 0x400, 0);
                Camera_Shake_80048A20(2);
                Effect_SpawnRings_800702E4(&e->pos, D_80141FB0_shockwaveLandRing, 1, 0, 0);
                FinalGet_ChunksBurst_8013D364(&e->pos);
                FinalGet_EffectBurst_8013DFB0(&e->pos);
                Sound_PlaySE_800878D0(0xB1);
                FinalGet_RumbleStrong_8013D89C();
            }
            break;
        case 2:
            s = 400;

            if (e->timer < 20) {
                s = e->timer * 20;
            }

            Effect_DrawTexturedSphere_8006E614(&e->pos, s + 0x70, 5, 0x808080);
            Effect_DrawTexturedSphere_8006E614(&e->pos, s + ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9), 1, 0x808080);
            FinalGet_AddHitSphere_8013D1FC(e, &D_80142338_boss, s, 0x400, 0x200);
            e->timer--;
            if (e->timer == 0) {
                e->state = 0;
                Effect_Spawn_80069918(0x112, &e->pos);
            } else if ((e->timer % 16) == 0) {
                for (k = 16; k > 0; k--) {
                    Effect_SpawnFrom_8006974C(0xCA, (SVECTOR *)&e->pos, D_80141F88_effectScripts, 0);
                }

                Effect_SpawnRings_800702E4(&e->pos, &D_80142004_shockwaveRings[e->ring * 84], 1, 0, 0);
                e->ring = 1;
                Sound_PlaySE_800878D0(0xB1);
            }

            if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) == 0) {
                Effect_SpawnZigzag_80070BD0(&e->pos, 0, 0x101, 0x1000);
            }

            FinalGet_RumbleFaint_8013D8C4();
            break;
        }
    }
}
