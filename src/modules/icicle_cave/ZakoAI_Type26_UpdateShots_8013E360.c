#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 model position (Zako.posX)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir): the shot's velocity, normalised by VectorNormalSS
} ShotTarget;

extern ZakoType26Shot D_801421D0_type26Shots[];
extern ShotTarget D_80142270_type26ShotModel;

extern void ZakoAI_Type26_ShotTrailEffect_8013E2E0(ZakoType26Shot *);
extern void ZakoAI_Type26_ShotBurstEffect_8013E320(ZakoType26Shot *);
extern s32 ZakoAI_Type26_ShotInGround_8013E2A4(ZakoType26Shot *);
extern void ZakoAI_Type26_DrawShot_8013E018(s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type26_UpdateShots_8013E360(Zako *self) {
    ZakoType26Shot *p;
    s32 i;
    s32 res;

    for (i = 7; i >= 0; i--) {
        p = &D_801421D0_type26Shots[i];
        if (p->timer != 0 && p->owner == self->slot) {
            p->timer++;
            p->vy += 4;
            ZakoAI_Type26_ShotTrailEffect_8013E2E0(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = Zako_PopHitResult_8005830C(self, 0);
            if (ZakoAI_Type26_ShotInGround_8013E2A4(p) != 0 || self->posY + 0x600 < p->y || res == 6) {
                p->timer = 0;
                ZakoAI_Type26_ShotBurstEffect_8013E320(p);
                Obj_PlaySE_80055424(self, 0x4D);
            } else {
                D_80142270_type26ShotModel.posX = p->x;
                D_80142270_type26ShotModel.posY = p->y;
                D_80142270_type26ShotModel.posZ = p->z;
                D_80142270_type26ShotModel.dir.vx = p->vx;
                D_80142270_type26ShotModel.dir.vy = p->vy;
                D_80142270_type26ShotModel.dir.vz = p->vz;
                VectorNormalSS(&D_80142270_type26ShotModel.dir, &D_80142270_type26ShotModel.dir);
                ZakoAI_Type26_DrawShot_8013E018(0, 3);
                self->hit[0] = Zako_AddHitSphere_8005815C(self, 0x1E, p->x, p->y, p->z, 1, 0x203);
            }
        }
    }
}
