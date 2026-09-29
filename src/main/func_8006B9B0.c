#include "ctx.h"

typedef struct UnkEC2A0 {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s16 unk2C;
    s16 unk2E;
    char pad30[0x4];
    s32 unk34;
    char pad38[0xF4];
    s32 unk12C;
    char pad130[0xC];
    s16 unk13C;
} UnkEC2A0;

typedef struct UnkBAE38 {
    u8 unk0;
    u8 unk1;
} UnkBAE38;

extern UnkEC2A0 D_800EC2A0_player;
extern UnkBAE38 D_800BAE38;
extern u16 D_800BAE3C;

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006B9B0(void) {
    SVECTOR sp10;
    s32 var_v0;
    s32 var_a0;

    sp10.vx = D_800EC2A0_player.unk24;
    sp10.vy = D_800BAE3C;
    sp10.vz = D_800EC2A0_player.unk2C;
    Effect_Spawn_80069918(0x101, &sp10);
    var_v0 = D_800EC2A0_player.unk34;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    var_a0 = 0x74;
    if ((var_v0 >= 0x11) && ((D_800EC2A0_player.unk12C - D_800EC2A0_player.unk28) < 0xC0)) {
        var_a0 = 0x9D;
    }
    Sound_PlaySE_800878D0(var_a0);
    D_800BAE38.unk1 = 0x34;
    D_800BAE38.unk0 = 0;
}
