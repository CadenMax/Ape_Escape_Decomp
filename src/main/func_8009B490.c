#include "ctx.h"

typedef struct {
    char pad[0xE0];
    s32 unkE0;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;

void func_8009B490(void) {
    D_800EC2A0_player.unkE0 = D_800EC2A0_player.unkE0 | 0x10;
}
