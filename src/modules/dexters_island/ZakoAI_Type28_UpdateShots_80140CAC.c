#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 position (Zako.posX offset)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} ShotTarget;

extern ZakoType28Shot D_801440F0_type28Shots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_80144190_type28ShotModel;

extern void ZakoAI_Type28_ShotTrail_80140C0C(ZakoType28Shot *);
extern void ZakoAI_Type28_ShotBurst_80140C4C(ZakoType28Shot *);
extern s32 ZakoAI_Type28_ShotHitGround_80140BC8(ZakoType28Shot *);
extern void ZakoAI_Type28_DrawShot_80140938(s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type28_UpdateShots_80140CAC(void) {
    ZakoType28Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = &D_80144190_type28ShotModel;

    for (i = 7; i >= 0; i--) {
        p = &D_801440F0_type28Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type28_ShotTrail_80140C0C(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (Zako_PopHitResult_8005830C(owner, 0) == 6) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_80140C4C(p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }

            if (ZakoAI_Type28_ShotHitGround_80140BC8(p) != 0 || owner->posY + 0x600 < p->y) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_80140C4C(p);
                continue;
            }

            g->posX = p->x;
            g->posY = p->y;
            g->posZ = p->z;
            g->dir.vx = p->vx;
            g->dir.vy = p->vy;
            g->dir.vz = p->vz;
            VectorNormalSS(&g->dir, &g->dir);
            ZakoAI_Type28_DrawShot_80140938(0, 3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}
