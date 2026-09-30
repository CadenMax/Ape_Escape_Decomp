#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type38_Leap_8013E7B8(Zako *arg0) {
    s32 var_v1;

    arg0->velY = (s16) (-(arg0->unkA8 + 7) * 11);
    if (arg0->unkA8 != 0) {
        var_v1 = Vec_Length_80046638(D_800EC2A0_player.posX - arg0->posX, 0, D_800EC2A0_player.posZ - arg0->posZ) / 22;
    } else {
        var_v1 = 0x11;
    }
    arg0->turnLeft = 0;
    arg0->unkDD = 0;
    arg0->flags.w = (arg0->flags.w | 0x400) & ~0x20;
    arg0->velX = (s16) ((arg0->dir.vx * var_v1) >> 12);
    arg0->velZ = (s16) ((arg0->dir.vz * var_v1) >> 12);
    Obj_PlaySE_80055424(arg0, 0x68);
}
