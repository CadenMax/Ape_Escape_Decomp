#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 func_80043420(s32, s32, s32);

s32 func_80064E64(void) {
    s16 result;
    result = (s16)func_80043420(D_800EC2A0_player.posX - ((s32)((u16)D_800EC2A0_player.dir.vx << 16) >> 21), D_800EC2A0_player.posY, D_800EC2A0_player.posZ - ((s32)((u16)D_800EC2A0_player.dir.vz << 16) >> 21));
    return result < (D_800EC2A0_player.posY + 0x100);
}
