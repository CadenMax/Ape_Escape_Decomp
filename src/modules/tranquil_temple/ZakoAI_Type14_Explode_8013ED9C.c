#include "ctx.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

s32 ZakoAI_Type14_Explode_8013ED9C(Zako *actor, s32 frames, s32 frame) {
    Vec3u pos;

    if (frame == 2) {
        Obj_PlaySE_80055424(actor, 0x79);
    }

    pos.x = actor->rootTrans[0];
    pos.y = actor->rootTrans[1];
    pos.z = actor->rootTrans[2];
    Zako_AddHitSphereNear_80058240(actor, (s16) (frame * 280 / frames), (s16) pos.x, (s16) pos.y, (s16) pos.z, actor->attack, actor->collFlags);
    return frame == frames;
}
