#include "ctx.h"

typedef struct {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

s32 func_800657F0(void) {
    s32 ret;

    ret = 0;
    if (*(u16 *)0x1F80005C == 0) {
        s32 dist;

        dist = (D_800EC2A0_player.unk30 * D_800EC2A0_player.unk30) + (D_800EC2A0_player.unk38 * D_800EC2A0_player.unk38);
        ret = dist > 0x400;
    }
    return ret;
}
