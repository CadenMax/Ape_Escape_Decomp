#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern s32 Vec_Length_80046638(s32 x, s32 y, s32 z);
extern void Obj_PlaySE_80055424(Zako *actor, s32 arg1);

void ZakoAI_Type38_Leap_8013E4FC(Zako *actor) {
    s32 var_v1;

    actor->velY = -(actor->unkA8 + 7) * 11;
    if (actor->unkA8 != 0) {
        var_v1 = Vec_Length_80046638(D_800EC2A0_player.posX - actor->posX, 0, D_800EC2A0_player.posZ - actor->posZ) / 22;
    } else {
        var_v1 = 0x11;
    }
    actor->turnLeft = 0;
    actor->unkDD = 0;
    actor->flags.w = (actor->flags.w | 0x400) & ~0x20;
    actor->velX = (actor->dir.vx * var_v1) >> 12;
    actor->velZ = (actor->dir.vz * var_v1) >> 12;
    Obj_PlaySE_80055424(actor, 0x68);
}
