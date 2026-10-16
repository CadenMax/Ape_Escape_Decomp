#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx;
    s16 unk2;
    s16 vz;
    s16 unk6;
} Vec8;

extern Player D_800EC2A0_player;

extern void *memset(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, Vec8 *, s32, s32);

void Zako_MoveTowardPlayer_800555F8(Zako *z, s32 speed) {
    Vec8 d;
    Vec8 tmp;

    memset(&tmp, 0, 8);
    tmp.vx = D_800EC2A0_player.posX - z->posX;
    tmp.vz = D_800EC2A0_player.posZ - z->posZ;
    d = tmp;
    Zako_SetMoveDir_80055544(z, &d, speed, 0);
}
