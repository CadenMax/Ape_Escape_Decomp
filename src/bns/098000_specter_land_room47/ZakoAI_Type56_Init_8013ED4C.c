#include "ctx.h"
#include "zako.h"

typedef struct {
    unsigned char pad0[0x20];
    short field20, field22, field24, flags26;
} Effect;

extern int D_80140D40_hittable, D_80140D44_rearmTimer, D_80140D48_type39Active;
extern Effect D_80140D00_upperCollider;
extern SVECTOR D_80140D38_upperTarget;
extern void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *);
extern void Collision_Set_80071EA4(int, Effect *, Zako *);
extern void Target_Add_8007CDE8(SVECTOR *);
extern void Zako_FacePathPoint_8005868C(Zako *, int);

void ZakoAI_Type56_Init_8013ED4C(Zako *actor)
{
    actor->shadowSize = 180;
    actor->attack = 1;
    actor->collFlags = 0x8103;
    actor->radius = 220;
    actor->viewRadius = 40;
    actor->turnSpeed = 56;
    actor->weight = 10;
    actor->life = 24;
    actor->size = 15;
    actor->hitAnim = 1;
    D_80140D40_hittable = 1;
    D_80140D44_rearmTimer = 0;
    D_80140D48_type39Active = 0;
    actor->flags.w = (actor->flags.w & ~0x1000) | 0x200000;
    D_80140D00_upperCollider.field20 = 160;
    D_80140D00_upperCollider.field22 = 360;
    D_80140D00_upperCollider.field24 = 1;
    D_80140D00_upperCollider.flags26 = 0x8103;
    ZakoAI_Type56_PlaceUpperCollider_8013EC24(actor);
    Collision_Set_80071EA4(4, &D_80140D00_upperCollider, actor);
    Target_Add_8007CDE8(&D_80140D38_upperTarget);
    if (actor->pathLen != 0) {
        Zako_FacePathPoint_8005868C(actor, 1);
    }
}
