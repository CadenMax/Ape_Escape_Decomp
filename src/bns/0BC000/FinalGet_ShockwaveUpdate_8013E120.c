#include "ctx.h"

typedef struct Pos {
    s16 x, y, z;
    u8 state;
    u8 timer;
    s32 pad8;
    s32 padC;
    s16 vx, vy, vz;
    u8 idx;
    u8 pad17;
} Pos;

typedef struct Bomb {
    s32 unk0;
    Pos p;
} Bomb;

extern Bomb D_801427A0_shockwave[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80141F88_fxScripts[];
extern u8 D_80141FB0_shockwaveLandRing[];
extern u8 D_80142004_shockwaveRings[];
extern u8 D_80142338_boss[];

extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnGlow_8006EDD8(Pos *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnRings_800702E4(Pos *, void *, s32, s32, s32);
extern void FinalGet_ChunksBurst_8013D364(Pos *);
extern void FinalGet_EffectBurst_8013DFB0(Pos *);
extern void Sound_PlaySE_800878D0(s32);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void func_8006E614(Pos *, s32, s32, s32);
extern void FinalGet_AddHitSphere_8013D1FC(Bomb *, void *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, Pos *);
extern void Effect_SpawnZigzag_80070BD0(Pos *, s32, s32, s32);
extern void FinalGet_RumbleFaint_8013D8C4(void);

void FinalGet_ShockwaveUpdate_8013E120(void) {
    SVECTOR v;
    Bomb *e;
    s32 i, k, s;

    i = 0;
    e = D_801427A0_shockwave;
    for (; i >= 0; i--, e++) {
        if (e->p.state == 0) {
            continue;
        }
        switch (e->p.state) {
        case 1:
            e->p.x += e->p.vx / 32;
            e->p.y += e->p.vy / 32;
            e->p.z += e->p.vz / 32;
            v.vx = e->p.x + e->p.vx / 16;
            v.vy = e->p.y + e->p.vy / 16;
            v.vz = e->p.z + e->p.vz / 16;
            for (k = 3; k >= 0; k--) {
                Effect_SpawnFrom_8006974C(0xC8, &v, D_80141F88_fxScripts, 0);
            }
            e->p.timer++;
            if (e->p.y >= -0xA00) {
                e->p.y = -0xA80;
                e->p.state = 2;
                e->p.timer = 0x41;
                Effect_SpawnGlow_8006EDD8(&e->p, 1, 0x400, 0);
                Camera_Shake_80048A20(2);
                Effect_SpawnRings_800702E4(&e->p, D_80141FB0_shockwaveLandRing, 1, 0, 0);
                FinalGet_ChunksBurst_8013D364(&e->p);
                FinalGet_EffectBurst_8013DFB0(&e->p);
                Sound_PlaySE_800878D0(0xB1);
                FinalGet_RumbleStrong_8013D89C();
            }
            break;
        case 2:
            s = 400;
            if (e->p.timer < 20) {
                s = e->p.timer * 20;
            }
            func_8006E614(&e->p, s + 0x70, 5, 0x808080);
            func_8006E614(&e->p, s + ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9), 1, 0x808080);
            FinalGet_AddHitSphere_8013D1FC(e, D_80142338_boss, s, 0x400, 0x200);
            e->p.timer--;
            if (e->p.timer == 0) {
                e->p.state = 0;
                Effect_Spawn_80069918(0x112, &e->p);
            } else if ((e->p.timer % 16) == 0) {
                for (k = 16; k > 0; k--) {
                    Effect_SpawnFrom_8006974C(0xCA, (SVECTOR *)&e->p, D_80141F88_fxScripts, 0);
                }
                Effect_SpawnRings_800702E4(&e->p, &D_80142004_shockwaveRings[e->p.idx * 84], 1, 0, 0);
                e->p.idx = 1;
                Sound_PlaySE_800878D0(0xB1);
            }
            if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) == 0) {
                Effect_SpawnZigzag_80070BD0(&e->p, 0, 0x101, 0x1000);
            }
            FinalGet_RumbleFaint_8013D8C4();
            break;
        }
    }
}
