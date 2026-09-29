#include "ctx.h"

typedef struct {
    char pad[0x118];
    s32 unk118;
    char pad2[0x124 - 0x118 - 4];
    s32 unk124;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;

void func_8006677C(void) {
    D_800EC2A0_player.unk124 = -D_800EC2A0_player.unk118 / 2;
}
