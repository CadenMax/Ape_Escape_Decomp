#include "ctx.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x32];
    u16 unk60;
    u16 unk62;
    u16 unk64;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;
extern void func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006AB70(void) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = D_800EC2A0_player.unk24 + ((s16)D_800EC2A0_player.unk60 / 12);
    sp18.vy = D_800EC2A0_player.unk28 - 0x80;
    sp18.vz = D_800EC2A0_player.unk2C + ((s16)D_800EC2A0_player.unk64 / 12);
    sp10 = sp18;
    Effect_Spawn_80069918(0x105, &sp10);
    Effect_Spawn_80069918(0x108, &sp10);
}
