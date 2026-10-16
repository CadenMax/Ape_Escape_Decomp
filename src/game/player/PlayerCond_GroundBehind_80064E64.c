#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Ground_GetHeight_80043420(s32, s32, s32);

// Player condition 61: the ground dir/32 behind Spike (0x80 units for a 0x1000 facing) is less than 0x100 below his feet. Ledge hang 0xE -> 0xF on it.
s32 PlayerCond_GroundBehind_80064E64(void) {
    s16 result;
    result = (s16)Ground_GetHeight_80043420(D_800EC2A0_player.posX - ((s32)((u16)D_800EC2A0_player.dir.vx << 16) >> 21), D_800EC2A0_player.posY, D_800EC2A0_player.posZ - ((s32)((u16)D_800EC2A0_player.dir.vz << 16) >> 21));
    return result < (D_800EC2A0_player.posY + 0x100);
}
