#include "ctx.h"
#include "zako.h"

typedef struct Shot {
    s16 x;
    s16 y;
    s16 z;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 timer;
    s16 owner;
    u8 pad10[4];
} Shot;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 position (Zako.posX offset)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} ShotTarget;

extern Shot D_8013F2A0_type28Shots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_8013F340_type28ShotModel;

extern void ZakoAI_Type28_ShotTrail_8013D9CC(Shot *);
extern void ZakoAI_Type28_ShotBurst_8013DA0C(Shot *);
extern s32 ZakoAI_Type28_ShotHitGround_8013D990(Shot *);
extern void ZakoAI_Type28_DrawShot_8013D700(s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type28_UpdateShots_8013DA94(void) {
    Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = &D_8013F340_type28ShotModel;

    for (i = 7; i >= 0; i--) {
        p = &D_8013F2A0_type28Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type28_ShotTrail_8013D9CC(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (Zako_PopHitResult_8005830C(owner, 0) == 6) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013DA0C(p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }

            if (ZakoAI_Type28_ShotHitGround_8013D990(p) != 0 || owner->posY + 0x600 < p->y) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013DA0C(p);
                continue;
            }

            g->posX = p->x;
            g->posY = p->y;
            g->posZ = p->z;
            g->dir.vx = p->vx;
            g->dir.vy = p->vy;
            g->dir.vz = p->vz;
            VectorNormalSS(&g->dir, &g->dir);
            ZakoAI_Type28_DrawShot_8013D700(0, 3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}
