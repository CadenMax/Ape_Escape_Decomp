#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern int abs(int);

void ZakoAI_Type14_Circle_8013EE70(Zako *actor) {
    s16 temp_a3;
    s16 range;
    s32 dist;
    s32 var;

    temp_a3 = actor->homeX;
    dist = Vec_Length_80046638(D_800EC2A0_player.posX - temp_a3, 0, D_800EC2A0_player.posZ - actor->homeZ, temp_a3);
    range = actor->areaRadius;
    var = (dist > range + 0x600) ? 8 : ((dist < range) ? 0x20 : (((0x600 - dist) / 64) + 8));
    Zako_OrbitPoint_80056258(actor, actor->homeX, actor->homeZ, actor->areaRadius, var);
    if (abs(actor->orbitAngle - actor->rotX) > 0x800) {
        Obj_PlaySE_80055424(actor, 0x2B);
    }
    actor->rotX = actor->orbitAngle;
}
