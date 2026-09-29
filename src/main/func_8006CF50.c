#include "ctx.h"

typedef struct Struct800EC2A0 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Struct800EC2A0;

extern u16 D_800AE9D0;
extern Struct800EC2A0 D_800EC2A0_player;
extern s32 D_800EC410;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006CF50(void) {
    s16 sp10[3];

    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp10[0] = D_800EC2A0_player.unk24 + (D_800AE9D0 >> 8) - 0x80;
    sp10[1] = D_800EC2A0_player.unk28 - 0x100;
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp10[2] = D_800EC2A0_player.unk2C + (D_800AE9D0 >> 8) - 0x80;
    Effect_Spawn_80069918(0x30, sp10);
    if (!(D_800EC410 & 3)) {
        Effect_Spawn_80069918(4, sp10);
    }
}
