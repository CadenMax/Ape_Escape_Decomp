#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type38_Leap_8013E7B8(Zako *z) {
    s32 speed;

    z->velY = (s16) (-(z->unkA8 + 7) * 11);

    if (z->unkA8 != 0) {
        speed = Vec_Length_80046638(D_800EC2A0_player.posX - z->posX, 0, D_800EC2A0_player.posZ - z->posZ) / 22;
    } else {
        speed = 0x11;
    }

    z->turnLeft = 0;
    z->unkDD = 0;
    z->flags.w = (z->flags.w | 0x400) & ~0x20;
    z->velX = (s16) ((z->dir.vx * speed) >> 12);
    z->velZ = (s16) ((z->dir.vz * speed) >> 12);
    Obj_PlaySE_80055424(z, 0x68);
}
