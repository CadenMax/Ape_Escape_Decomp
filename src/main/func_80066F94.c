#include "ctx.h"

typedef struct {
    u8 pad[0xE0];
    s32 unkE0;
} UnkStruct_800EC2A0;

extern UnkStruct_800EC2A0 D_800EC2A0_player;

void func_80066F94(void) {
    D_800EC2A0_player.unkE0 |= 0x40;
}
