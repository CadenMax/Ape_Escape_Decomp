#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Vec_Length_80046638(s32, s32, s32);

void ZakoAI_Type02_StartLeap_801412C4(Zako *z) {
    s32 dx;
    s32 dz;
    s32 speed;

    z->velY = -0x62;
    z->state = 3;

    if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius) != 0) {
        dx = D_800EC2A0_player.posX - z->posX;
        dz = D_800EC2A0_player.posZ - z->posZ;
    } else {
        dx = z->homeX - z->posX;
        dz = z->homeZ - z->posZ;
    }

    // the Vec_Length result is discarded; the velocity below uses the current dir
    if (((dx < 0 ? -dx : dx) >= 0x14) || ((dz < 0 ? -dz : dz) >= 0x14)) {
        Vec_Length_80046638(dx, 0, dz);
    }

    speed = 0xA;
    z->turnLeft = 0;
    z->unk8F = 0;
    z->velX = (z->dir.vx * speed) >> 0xC;
    z->velZ = (z->dir.vz * speed) >> 0xC;
}
