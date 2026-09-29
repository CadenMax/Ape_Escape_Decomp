#include "ctx.h"

typedef struct {
    u8 pad[0x18];
    u16 unk18;
    u8 pad2[0x1C];
    s32 unk38;
} Struct_800EC0D0;

typedef struct {
    u8 pad[0x100];
    u16 unk100;
    u8 pad2[0x20];
    s32 unk124;
} Struct_800EC2A0;

extern Struct_800EC0D0 D_800EC0D0;
extern Struct_800EC2A0 D_800EC2A0_player;

void func_80066028(void) {
    D_800EC2A0_player.unk100 = D_800EC0D0.unk18;
    D_800EC2A0_player.unk124 = D_800EC0D0.unk38 << 5;
}
