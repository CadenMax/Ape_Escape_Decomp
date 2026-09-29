#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 pad1;
    s16 unk28;
    s16 pad2;
    s16 unk2C;
    u8 pad3[0x60 - 0x2E];
    u16 unk60;
    s16 pad4;
    u16 unk64;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

void func_8006BF70(void) {
    s16 buf[3];

    buf[0] = D_800EC2A0_player.unk24 - ((s32)(D_800EC2A0_player.unk60 << 16) >> 22);
    buf[1] = D_800EC2A0_player.unk28 - 0x30;
    buf[2] = D_800EC2A0_player.unk2C - ((s32)(D_800EC2A0_player.unk64 << 16) >> 22);
    Effect_Spawn_80069918(0x14, buf);
    Effect_Spawn_80069918(0x15, buf);
}
