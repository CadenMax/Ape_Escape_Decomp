#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Vec_Length_80046638(s32, s32, s32);

void ZakoAI_Type02_StartLeap_801412C4(Zako *arg0) {
    s32 dx;
    s32 dz;
    s32 speed;

    arg0->velY = -0x62;
    arg0->state = 3;
    if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius) != 0) {
        dx = D_800EC2A0_player.posX - arg0->posX;
        dz = D_800EC2A0_player.posZ - arg0->posZ;
    } else {
        dx = arg0->homeX - arg0->posX;
        dz = arg0->homeZ - arg0->posZ;
    }
    if (((dx < 0 ? -dx : dx) >= 0x14) || ((dz < 0 ? -dz : dz) >= 0x14)) {
        Vec_Length_80046638(dx, 0, dz);
    }
    speed = 0xA;
    arg0->turnLeft = 0;
    arg0->unk8F = 0;
    arg0->velX = (arg0->dir.vx * speed) >> 0xC;
    arg0->velZ = (arg0->dir.vz * speed) >> 0xC;
}
