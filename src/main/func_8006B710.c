#include "ctx.h"

typedef struct {
    char pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct8006B710;

extern Struct8006B710 D_800EC2A0_player;
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006B710(void) {
    u16 buf[3];

    buf[0] = (u16) D_800EC2A0_player.unk24;
    buf[1] = func_80043420(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
    buf[2] = (u16) D_800EC2A0_player.unk2C;
    Effect_Spawn_80069918(5, buf);
}
