#include "ctx.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

s32 ZakoAI_Type14_Explode_8013ED9C(Zako *actor, s32 arg1, s32 arg2) {
    Vec3u v;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(actor, 0x79);
    }
    v.x = actor->rootTrans[0];
    v.y = actor->rootTrans[1];
    v.z = actor->rootTrans[2];
    Zako_AddHitSphereNear_80058240(actor, (s16) (arg2 * 280 / arg1), (s16) v.x, (s16) v.y, (s16) v.z, actor->attack, actor->collFlags);
    return arg2 == arg1;
}
