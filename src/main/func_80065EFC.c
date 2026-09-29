#include "ctx.h"

typedef struct {
    char pad[0x100];
    s16 unk100;
    char pad2[0x22];
    s32 unk124;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;
extern void Pad_Vibrate_8001418C(s32, s32, s32);

void func_80065EFC(void) {
    D_800EC2A0_player.unk100 = 0;
    D_800EC2A0_player.unk124 = 0;
    Pad_Vibrate_8001418C(1, 0xFF, 0x14);
}
