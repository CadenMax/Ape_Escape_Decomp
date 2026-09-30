#include "ctx.h"

typedef struct {
    u8 pad0[0x2C];
    u32 unk2C;
} Ent;

typedef struct {
    s32 vx, vy, vz;
} Vec3i;

typedef struct {
    u16 vx, vy, vz, pad;
} USVEC;

typedef struct {
    Ent *unk0;
    SVECTOR trail[8];
    SVECTOR target;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad52;
    u8 state;
    u8 pad55;
    s8 size;
    u8 pad57;
    u16 timer;
    u16 count;
} Rocket;

extern Rocket D_80140948_missiles[];
extern u16 D_800AE9D0_rand1;
extern u8 D_801403A0_missileTrailRing[];
extern u8 D_80140394_fxScripts[];
extern u8 D_80140470_bossParts[];
extern u8 D_80140448_missileTrailTexture[];

extern void func_8006E614(void *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80030200(USVEC *, USVEC *);
extern void SpecterLand_Boss1_AddHitSphere_8013D708(Rocket *, void *, s32);
extern void Shadow_Draw_8001F624(Vec3i *, s32, s32, s32);
extern void SpecterLand_Boss1_DropItem_8013D078(void *);
extern void Effect_DrawStrip_8006F430(void *, s32, void *, s32);

void SpecterLand_Boss1_UpdateMissiles_8013DEEC(void) {
    USVEC d;
    Vec3i v2;
    Vec3i v;
    Rocket *q;
    s32 i;
    s32 j;
    s32 k;
    u16 r;
    s32 n;
    u8 c;

    for (i = 3, q = D_80140948_missiles; i >= 0; i--, q++) {
        if (q->state == 0) {
            continue;
        }
        for (j = 6; j >= 0; j--) {
            q->trail[j + 1] = q->trail[j];
        }
        switch (q->state) {
        case 1:
            q->size = 1;
            c = 0x40 - q->timer;
            func_8006E614(&q->trail[0], q->timer * 24, 4, (c << 16) | (c << 8) | c);
            q->timer = q->timer * 3 / 4;
            if (q->timer == 0) {
                n = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80;
                q->vy = -((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 11) - 0x18;
                q->vx = n / 3;
                q->vz = -((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) / 4;
                q->state = 2;
                q->count = 0;
                Effect_SpawnRings_800702E4(&q->trail[0], D_801403A0_missileTrailRing, 1, 0, &q->vx);
                Camera_Shake_80048A20(0);
                Effect_Spawn_80069918(4, &q->trail[0]);
                for (k = 0; k < 5; k++) {
                    Effect_SpawnFrom_8006974C(0xC8, &q->trail[0], D_80140394_fxScripts, 0);
                }
                Sound_PlaySE_800878D0(0x8F);
                Sound_PlaySE_800878D0(0x77);
            }
            break;
        case 2:
            q->count++;
            if (q->size < 0x14) {
                q->size += 2;
            }
            d.vx = q->target.vx - q->trail[0].vx;
            d.vy = q->target.vy - q->trail[0].vy;
            d.vz = q->target.vz - q->trail[0].vz;
            if (func_80030200(&d, &d) <= 0x960F || q->count >= 0x40 ||
                (q->unk0 != 0 && (q->unk0->unk2C >> 28) == 6)) {
                q->trail[0].vy = -0x3620;
                q->state = 3;
                q->timer = q->count;
                Effect_Spawn_80069918(0x113, &q->trail[0]);
                Effect_SpawnRings_800702E4(&q->trail[0], D_801403A0_missileTrailRing, 1, 0, 0);
            } else {
                SpecterLand_Boss1_AddHitSphere_8013D708(q, D_80140470_bossParts, 0x80);
            }
            q->vx = (q->vx * 925) >> 10;
            q->vy = (q->vy * 925) >> 10;
            q->vz = (q->vz * 925) >> 10;
            q->vx = q->vx + ((s16)d.vx >> 8);
            { u16 t = q->vy + 4; q->vy = t + ((s16)d.vy >> 8); }
            q->vz = q->vz + ((s16)d.vz >> 8);
            q->trail[0].vx += q->vx;
            q->trail[0].vy += q->vy;
            q->trail[0].vz += q->vz;
            q->vx = q->vx < -0xC4 ? -0xC4 : (q->vx > 0xC4 ? 0xC4 : q->vx);
            q->vy = q->vy < -0xC4 ? -0xC4 : (q->vy > 0xC4 ? 0xC4 : q->vy);
            q->vz = q->vz < -0xC4 ? -0xC4 : (q->vz > 0xC4 ? 0xC4 : q->vz);
            if (q->trail[0].vy >= -0x3640) {
                q->trail[0].vy = -0x3640;
            }
            v.vx = q->trail[0].vx;
            v.vy = q->trail[0].vy;
            v.vz = q->trail[0].vz;
            v2 = v;
            Shadow_Draw_8001F624(&v2, -0x3610, 0x40, 0);
            break;
        case 3:
            if (--q->timer == 0) {
                q->state = 0;
                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xF) == 0) {
                    SpecterLand_Boss1_DropItem_8013D078(&q->trail[0]);
                }
            }
            break;
        }
    }
    for (i = 3, q = D_80140948_missiles; i >= 0; i--, q++) {
        if (q->state != 0) {
            Effect_DrawStrip_8006F430(&q->trail[0], 7, D_80140448_missileTrailTexture, q->size);
        }
    }
}
