#include "ctx.h"

typedef struct {
    u8 pad[0xDE];
    u16 unkDE;
} D_800EC2A0_t;

extern D_800EC2A0_t D_800EC2A0_player;

s32 func_80064E40(void) {
    u16 temp_v0;

    temp_v0 = D_800EC2A0_player.unkDE - 1;
    D_800EC2A0_player.unkDE = temp_v0;
    return (temp_v0 << 0x10) == 0;
}
