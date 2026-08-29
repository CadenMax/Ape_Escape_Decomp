#include "ctx.h"

typedef struct Actor {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Actor;

extern VECTOR D_80143170;

void func_8013F844(Actor *arg0) {
    s32 x;
    s32 z;

    x = arg0->unk60;
    z = arg0->unk64;
    D_80143170.vx = arg0->unk24 + ((x * 75) >> 9);
    D_80143170.vy = arg0->unk28 + 0x212;
    D_80143170.vz = arg0->unk2C + ((z * 75) >> 9);
}
