#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 PlayerCond_OnGround_80065344(void);

s32 PlayerCond_StandInWater_80065964(void) {
    s32 ret;
    s32 x;
    s32 y;
    u16 flags;

    ret = 0;
    flags = D_800EC2A0_player.area;
    if (((flags >> 12) == 1) && (flags & 0xF)) {
        x = D_800EC2A0_player.slopeX;
        y = D_800EC2A0_player.slopeZ;

        if (x < 0) {
            x = -x;
        }

        if (y < 0) {
            y = -y;
        }

        x += y;
        if (x < 0x200) {
            ret = PlayerCond_OnGround_80065344() != 0;
        }
    }

    return ret;
}
