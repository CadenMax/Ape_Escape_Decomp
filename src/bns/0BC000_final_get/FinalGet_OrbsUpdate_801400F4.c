#include "ctx.h"
#include "finalget.h"
#include "player.h"

extern FinalGetOrb D_80142940_orbs[];
extern FinalGetBoss D_80142338_boss;
extern Player D_800EC2A0_player;
extern FinalGetCtl D_80142320_bossCtl;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141F88_fxScripts[];
extern u8 D_801421FC_orbBurstRing[];

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Effect_SpawnGlow_8006EDD8(void *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void FinalGet_OrbDropItem_8013D914(void *);
extern void FinalGet_OrbHitSphere_8013D310(FinalGetOrb *, FinalGetBoss *, s32, s32);
extern void Effect_DrawTexturedSphere_8006E614(void *, s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);

void FinalGet_OrbsUpdate_801400F4(void) {
    SVECTOR d;
    VECTOR vb;
    VECTOR va;
    FinalGetOrb *p;
    FinalGetBoss *o = &D_80142338_boss;
    s32 i;
    s32 r;
    s32 t;
    s32 n;

    for (i = 3, p = D_80142940_orbs; i >= 0; i--, p++) {
        if (p->state == 0) {
            continue;
        }
        switch (p->state) {
        case 1:
            p->angB = (p->angB + p->dAngB) % 0x1000;
            p->angA = (p->angA + 0xAA) % 0x1000;
            r = p->timer & 0x1F;
            if (r >= 16) {
                r = 31 - r;
            }
            r = r * 8 + 0x100;
            p->pos.vx = o->posX + ((func_8002FC40(p->angB) * r) >> 12);
            t = ((func_8002FB70(p->angA) * r) >> 13) + 0x100;
            p->pos.vy = o->posY - t;
            p->pos.vz = o->posZ + ((func_8002FB70(p->angB) * r) >> 12);
            Effect_SpawnFrom_8006974C(0xCB, &p->pos, D_80141F88_fxScripts, 0);
            if (p->timer > 0x80) {
                p->state = 2;
                p->vx = (p->pos.vx - o->posX) / 8;
                p->vy = (p->pos.vy - o->posY) / 8 - 0x30;
                p->vz = (p->pos.vz - o->posZ) / 8;
                Sound_PlaySE_800878D0(0x8F);
                if (D_80142320_bossCtl.orbLaunchSE != 0) {
                    Sound_PlaySE_800878D0(0xB2);
                    D_80142320_bossCtl.orbLaunchSE = 0;
                }
            }
            p->bright = p->timer + 0x18;
            if (p->bright > 0x60) {
                p->bright = 0x60;
            }
            if (p->timer < 0x10) {
                p->size = (0x10 - p->timer) * 8 + 0x10;
            } else {
                p->size = p->timer + 0x10;
                if (p->size > 0x60) {
                    p->size = 0x60;
                }
            }
            break;
        case 2:
            p->pos.vx += p->vx;
            p->pos.vy += p->vy;
            p->pos.vz += p->vz;
            p->vx = p->vx * 7 / 8;
            p->vy = p->vy * 7 / 8;
            p->vz = p->vz * 7 / 8;
            d.vx = D_800EC2A0_player.posX - p->pos.vx;
            d.vy = D_800EC2A0_player.posY - (s16)(p->pos.vy + 0x10);
            d.vz = D_800EC2A0_player.posZ - p->pos.vz;
            func_80030200(&d, &d);
            p->vx += d.vx / 256;
            p->vz += d.vz / 256;
            if ((p->pos.vx - D_800EC2A0_player.posX) * (p->pos.vx - D_800EC2A0_player.posX) +
                (p->pos.vz - D_800EC2A0_player.posZ) * (p->pos.vz - D_800EC2A0_player.posZ) <= 0xFFFF || p->timer >= 0xB5) {
                p->vy += 8;
            } else {
                p->vy += d.vy / 256;
            }
            p->vx = p->vx < -0x30 ? -0x30 : (p->vx > 0x30 ? 0x30 : p->vx);
            p->vz = p->vz < -0x30 ? -0x30 : (p->vz > 0x30 ? 0x30 : p->vz);
            Effect_SpawnFrom_8006974C(0xCC, &p->pos, D_80141F88_fxScripts, 0);
            if (p->pos.vy >= -0xA20 || (p->shape != 0 && (p->shape->contact >> 28) == 6)) {
                p->state = 0;
                p->pos.vy = -0xA20;
                Camera_Shake_80048A20(0);
                Effect_Spawn_80069918(0x112, &p->pos);
                Effect_SpawnGlow_8006EDD8(&p->pos, 5, 0x12C, 0);
                Effect_SpawnRings_800702E4(&p->pos, D_801421FC_orbBurstRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x93);
                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
                    FinalGet_OrbDropItem_8013D914(&p->pos);
                }
                continue;
            }
            FinalGet_OrbHitSphere_8013D310(p, &D_80142338_boss, 0x50, 0x200);
            break;
        }
        if (p->timer < 0xFF) {
            p->timer++;
        }
        n = 3;
        r = (p->bright << 16) | (p->bright << 8) | p->bright;
        if (p->state == 2) {
            n = 5;
        }
        Effect_DrawTexturedSphere_8006E614(&p->pos, p->size, n, r);
        Effect_DrawTexturedSphere_8006E614(&p->pos, p->size / 2, 1, r);
        func_800A3820(&va, 0, 16);
        va.vx = p->pos.vx;
        va.vy = p->pos.vy;
        va.vz = p->pos.vz;
        vb = va;
        Shadow_Draw_8001F624(&vb, -0xA10, 0x40, 0);
    }
}
