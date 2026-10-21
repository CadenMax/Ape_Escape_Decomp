#include "ctx.h"
#include "player.h"
#include "room46boss.h"

typedef struct {
    s32 w[4];
} Tbl;

extern Tbl D_80141394_missileScale;
extern Room46BossMissile D_801418A0_missiles[8];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141640_effectScripts[];
extern Room46BossBody D_80142260_bossBody;

extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void SpecterLand_AddHitSphere_8013D890(void *, void *, s32, s32);
extern void VectorNormalSS(void *, void *);
extern void SpecterLand_DrawModel_8013D63C(Room46BossMissile *, Tbl *, s32);

void SpecterLand_Room46Boss_MissilesUpdate_8013F6F8(void) {
    Tbl t;
    SVECTOR a;
    SVECTOR b;
    s32 i;
    u16 r;
    Room46BossMissile *p;

    t = D_80141394_missileScale;
    i = 0;
    p = D_801418A0_missiles;
    for (; i < 8; i++, p++) {
        if (p->active != 0) {
            if (p->posZ >= -0x1917 || D_800EC2A0_player.posZ - 0x400 < p->posZ) {
                r = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r;
                r >>= 8;
                p->velY += (r & 3) + 5;
                r = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r;
                r >>= 8;
                p->velZ += (r & 1) + 1;
            }

            p->posX += p->velX + (D_800EC2A0_player.posX - p->posX) / 64;
            p->posY += p->velY;
            p->posZ += p->velZ;
            p->velY++;
            p->velZ += 3;

            if (p->posY >= -0xA20) {
                a.vx = p->posX;
                a.vy = -0xA40;
                a.vz = p->posZ;
                Effect_Spawn_80069918(0x102, &a);
                Sound_PlaySE_800878D0(0x4D);
                Camera_Shake_80048A20(0);
                p->active = 0;
            }

            b.vx = p->posX;
            b.vy = p->posY;
            b.vz = p->posZ + 0x20;
            Effect_SpawnFrom_8006974C(0xCC, &b, D_80141640_effectScripts, 0);
            p->cur.vx = p->posX;
            p->cur.vy = p->posY;
            p->cur.vz = p->posZ;
            SpecterLand_AddHitSphere_8013D890(&p->shape, &D_80142260_bossBody, 0x50, 0x200);
            VectorNormalSS(&p->velX, &p->dir);
            p->animFrame = 0;
            SpecterLand_DrawModel_8013D63C(p, &t, 0);
        }
    }
}
