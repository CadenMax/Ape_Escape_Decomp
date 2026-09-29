#include "ctx.h"

typedef struct Actor {
    char pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
} Actor;

typedef struct Camera {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Camera;

extern Camera D_800EC2A0_player;

s32 func_8013D520(Actor *arg0) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = D_800EC2A0_player.unk24 - arg0->unk9A;
    dz = D_800EC2A0_player.unk2C - arg0->unk9E;
    r = arg0->unkA4 + 0xC8;
    return (r * r) < ((dx * dx) + (dz * dz));
}
