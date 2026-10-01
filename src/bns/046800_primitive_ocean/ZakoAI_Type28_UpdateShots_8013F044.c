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
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    SVECTOR unk60;
} ShotTarget;

extern Shot D_80141758_type28Shots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_801417F8_type28ShotModel;

extern void ZakoAI_Type28_ShotTrailFx_8013EFA4(Shot *);
extern void ZakoAI_Type28_ShotBurst_8013EFE4(Shot *);
extern s32 ZakoAI_Type28_ShotBelowGround_8013EF68(Shot *);
extern void ZakoAI_Type28_DrawShot_8013ECD8(s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type28_UpdateShots_8013F044(void) {
    Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = &D_801417F8_type28ShotModel;

    for (i = 7; i >= 0; i--) {
        p = &D_80141758_type28Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type28_ShotTrailFx_8013EFA4(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            if (Zako_PopHitResult_8005830C(owner, 0) == 6) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013EFE4(p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }
            if (ZakoAI_Type28_ShotBelowGround_8013EF68(p) != 0 || owner->posY + 0x600 < p->y) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013EFE4(p);
                continue;
            }
            g->unk24 = p->x;
            g->unk28 = p->y;
            g->unk2C = p->z;
            g->unk60.vx = p->vx;
            g->unk60.vy = p->vy;
            g->unk60.vz = p->vz;
            func_80030200(&g->unk60, &g->unk60);
            ZakoAI_Type28_DrawShot_8013ECD8(0, 3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}
