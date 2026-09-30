#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

s32 ZakoAI_Type14_ExplosionStep_8013EC28(Zako *arg0, s32 arg1, s32 arg2) {
    Vec3s rot;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(arg0, 0x79);
    }
    rot.x = arg0->rootTrans[0];
    rot.y = arg0->rootTrans[1];
    rot.z = arg0->rootTrans[2];
    Zako_AddHitSphereNear_80058240(arg0, (s16)((arg2 * 0x118) / arg1), rot.x, rot.y, rot.z, arg0->attack, arg0->collFlags);
    return arg2 == arg1;
}
