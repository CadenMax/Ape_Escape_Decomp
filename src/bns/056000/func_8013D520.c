#include "ctx.h"
#include "player.h"

typedef struct Actor {
    char pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
} Actor;

extern Player D_800EC2A0_player;

s32 func_8013D520(Actor *arg0) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = D_800EC2A0_player.posX - arg0->unk9A;
    dz = D_800EC2A0_player.posZ - arg0->unk9E;
    r = arg0->unkA4 + 0xC8;
    return (r * r) < ((dx * dx) + (dz * dz));
}
