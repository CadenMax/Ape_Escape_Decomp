#include "ctx.h"

typedef struct {
    s8 pad[0x24];
    s16 unk24;
    s16 pad2[1];
    s16 unk28;
    s16 pad3[1];
    s16 unk2C;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;
extern void func_8006B5D0(s16 a0, s16 a1, s16 a2);

void func_8006BFE4(void) {
    func_8006B5D0(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
}
