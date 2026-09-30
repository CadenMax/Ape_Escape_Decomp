#include "ctx.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s32, s32, s32, s32, s32);

s32 ZakoAI_Type14_ExplosionStep_8013F4F0(Zako *arg0, s32 arg1, s32 arg2) {
    Vec3u sp20;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(arg0, 0x79);
    }
    sp20.x = arg0->rootTrans[0];
    sp20.y = arg0->rootTrans[1];
    sp20.z = arg0->rootTrans[2];
    Zako_AddHitSphereNear_80058240(arg0, (s16) ((arg2 * 0x118) / arg1), (s16) sp20.x, (s16) sp20.y, (s16) sp20.z, arg0->attack, arg0->collFlags);
    return arg2 == arg1;
}
