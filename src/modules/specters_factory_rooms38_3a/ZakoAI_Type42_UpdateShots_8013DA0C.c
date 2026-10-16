#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 shell model position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing: the shot velocity normalized
} ShotTarget;

extern ZakoType42Shot D_80141738_type42Shots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_801418D8_type42ShellModel;

extern void ZakoAI_Type42_ShotTrail_8013D98C(ZakoType42Shot *);
extern void ZakoAI_Type42_ShotBurst_8013D9CC(ZakoType42Shot *);
extern s32 ZakoAI_Type42_ShotHitGround_8013D948(ZakoType42Shot *);
extern void ZakoAI_Type42_DrawPart_8013D41C(s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Vec3s *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type42_UpdateShots_8013DA0C(void) {
    Vec3s pos;
    Vec3s tmp;
    ZakoType42Shot *p;
    Zako *owner;
    s32 i;
    s32 res;
    ShotTarget *g = &D_801418D8_type42ShellModel;

    for (i = 3; i >= 0; i--) {
        p = &D_80141738_type42Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += p->gravity;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type42_ShotTrail_8013D98C(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = Zako_PopHitResult_8005830C(owner, 0);
            if (ZakoAI_Type42_ShotHitGround_8013D948(p) != 0 || owner->posY + 0x600 < p->y || res == 6) {
                tmp.x = p->x;
                tmp.y = p->y;
                tmp.z = p->z;
                pos = tmp;
                Sound_PlaySEAt_80087AF8(0x4D, &pos);
                p->timer = 0;
                ZakoAI_Type42_ShotBurst_8013D9CC(p);
            } else {
                g->posX = p->x;
                g->posY = p->y;
                g->posZ = p->z;
                g->dir.vx = p->vx;
                g->dir.vy = p->vy;
                g->dir.vz = p->vz;
                VectorNormalSS(&g->dir, &g->dir);
                ZakoAI_Type42_DrawPart_8013D41C(3);
                owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x64, p->x, p->y, p->z, 0x201, 0x203);
            }
        }
    }
}
