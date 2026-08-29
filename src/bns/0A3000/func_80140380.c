#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
    char pad2E[0x32];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Actor;

void func_80140380(Actor *arg0, SVECTOR *arg1, s32 arg2) {
    arg1->vx = arg0->unk24 + ((arg0->unk60 * arg2) >> 12);
    arg1->vy = (arg0->unk28 + ((arg0->unk62 * arg2) >> 12)) - 0x4C;
    arg1->vz = arg0->unk2C + ((arg0->unk64 * arg2) >> 12);
}
