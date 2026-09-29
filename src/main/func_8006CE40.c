#include "ctx.h"

typedef struct Struct800E6990 {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x13];
    u8 unk46;
} Struct800E6990;

typedef struct Struct800B4E48 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct800B4E48;

typedef struct Struct800EC2A0 {
    u8 pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x24];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Struct800EC2A0;

extern Struct800E6990 D_800E6990_cameraCtl;
extern Struct800B4E48 D_800B4E48;
extern Struct800EC2A0 D_800EC2A0_player;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006CE40(void) {
    s16 sp10[3];

    if (D_800E6990_cameraCtl.unk32 != 1 && D_800E6990_cameraCtl.unk46 != 1) {
        sp10[0] = D_800B4E48.unk0 + D_800EC2A0_player.unk60 / 64 + D_800EC2A0_player.unk30 * 4;
        sp10[1] = D_800B4E48.unk2 + D_800EC2A0_player.unk34 * 4;
        sp10[2] = D_800B4E48.unk4 + D_800EC2A0_player.unk64 / 64 + D_800EC2A0_player.unk38 * 4;
        Effect_Spawn_80069918(0x115, sp10);
    }
}
