#include "ctx.h"

typedef struct UnkRegs803F0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 slopeX;                         // 0x0C ground slope along x
    u16 slopeZ;                         // 0x0E ground slope along z
} UnkRegs803F0;

typedef struct UnkOut800433D0 {
    u16 slopeX;                         // ground slope along x (from the hit record)
    u16 slopeZ;                         // ground slope along z
} UnkOut800433D0;

extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Ground height at (x, y, z) from the room's ground data (Ground_GetHeight_80043420), with
// two surface values copied to *out. Player_Update stores the result as player
// +0x12C: in PCSX-Redux it stayed -1536 while Spike's y rose to -1710 in a jump.
s16 Ground_HeightAt_800433D0(s32 x, s32 y, s32 z, UnkOut800433D0 *out) {
    UnkRegs803F0 *regs = (UnkRegs803F0 *)0x1F8003F0;
    s16 height;

    height = Ground_GetHeight_80043420(x, y, z);
    out->slopeZ = regs->slopeZ;
    out->slopeX = regs->slopeX;
    return height;
}
