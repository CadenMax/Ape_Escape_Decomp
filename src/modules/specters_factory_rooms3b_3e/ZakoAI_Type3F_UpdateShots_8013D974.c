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
    s16 gravity;                        // 0x10 added to vy every frame
    u8 pad12[2];
} Shot;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 shell model position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing: the shot velocity normalized
} ShotTarget;

extern Shot D_80141DF0_type3FShots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_80141F90_type3FShellModel;

extern void ZakoAI_Type3F_ShotTrail_8013D810(Shot *);
extern void ZakoAI_Type3F_EndShot_8013D890(Shot *, s32);
extern s32 ZakoAI_Type3F_ShotHitGround_8013D7CC(Shot *);
extern void ZakoAI_Type3F_DrawPart_8013D208(s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type3F_UpdateShots_8013D974(void) {
    Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = &D_80141F90_type3FShellModel;

    for (i = 3; i >= 0; i--) {
        p = &D_80141DF0_type3FShots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += p->gravity;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type3F_ShotTrail_8013D810(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (Zako_PopHitResult_8005830C(owner, 0) == 6 || owner->posY + 0x600 < p->y) {
                ZakoAI_Type3F_EndShot_8013D890(p, 0);
            }

            if (ZakoAI_Type3F_ShotHitGround_8013D7CC(p) != 0) {
                ZakoAI_Type3F_EndShot_8013D890(p, 1);
                continue;
            }

            g->posX = p->x;
            g->posY = p->y;
            g->posZ = p->z;
            g->dir.vx = p->vx;
            g->dir.vy = p->vy;
            g->dir.vz = p->vz;
            VectorNormalSS(&g->dir, &g->dir);
            ZakoAI_Type3F_DrawPart_8013D208(3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x64, p->x, p->y, p->z, 0x201, 0x203);
        }
    }
}
