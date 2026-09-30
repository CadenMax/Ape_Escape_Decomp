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

extern Shot D_801412E0_type26Shots[];
extern ShotTarget D_80141380_type26ShotModel;

extern void ZakoAI_Type26_ShotTrailFX_8013F654(Shot *);
extern void ZakoAI_Type26_ShotBurstFX_8013F694(Shot *);
extern s32 ZakoAI_Type26_ShotInGround_8013F618(Shot *);
extern void ZakoAI_Type26_DrawShot_8013F38C(s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type26_UpdateShots_8013F6D4(Zako *self) {
    Shot *p;
    s32 i;
    s32 res;

    for (i = 7; i >= 0; i--) {
        p = &D_801412E0_type26Shots[i];
        if (p->timer != 0 && p->owner == self->slot) {
            p->timer++;
            p->vy += 4;
            ZakoAI_Type26_ShotTrailFX_8013F654(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = Zako_PopHitResult_8005830C(self, 0);
            if (ZakoAI_Type26_ShotInGround_8013F618(p) != 0 || self->posY + 0x600 < p->y || res == 6) {
                p->timer = 0;
                ZakoAI_Type26_ShotBurstFX_8013F694(p);
                Obj_PlaySE_80055424(self, 0x4D);
            } else {
                D_80141380_type26ShotModel.unk24 = p->x;
                D_80141380_type26ShotModel.unk28 = p->y;
                D_80141380_type26ShotModel.unk2C = p->z;
                D_80141380_type26ShotModel.unk60.vx = p->vx;
                D_80141380_type26ShotModel.unk60.vy = p->vy;
                D_80141380_type26ShotModel.unk60.vz = p->vz;
                func_80030200(&D_80141380_type26ShotModel.unk60, &D_80141380_type26ShotModel.unk60);
                ZakoAI_Type26_DrawShot_8013F38C(0, 3);
                self->hit[0] = Zako_AddHitSphere_8005815C(self, 0x1E, p->x, p->y, p->z, 1, 0x203);
            }
        }
    }
}
