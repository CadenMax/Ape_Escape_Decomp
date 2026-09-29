#include "ctx.h"

typedef struct {
    char pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;

// True when Spike is within horizontal radius `arg2` of point (arg0, arg1) (x, z).
s32 Player_WithinXZ_80057114(s32 arg0, s32 arg1, s32 arg2) {
    s32 dx;
    s32 dz;

    dx = D_800EC2A0_player.unk24 - arg0;
    dz = D_800EC2A0_player.unk2C - arg1;
    return ((dx * dx) + (dz * dz)) < (arg2 * arg2);
}
