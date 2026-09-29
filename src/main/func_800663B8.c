#include "ctx.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x60 - 0x30];
    Vec8 unk60;
    u8 unk68[0x74 - 0x68];
    Vec8 unk74;
    u8 unk7C[0x120 - 0x7C];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Struct800EC2A0;

typedef struct {
    u8 unk0[0x19C];
    Vec8 unk19C;
} Struct800E53E0;

extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;
extern void func_8007B3D4(s32 arg0);

void func_800663B8(void) {
    D_800EC2A0_player.unk24 -= D_800EC2A0_player.unk60.vx / 32;
    D_800EC2A0_player.unk2C -= D_800EC2A0_player.unk60.vz / 32;
    D_800EC2A0_player.unk120 = -D_800EC2A0_player.unk60.vx * 16;
    D_800EC2A0_player.unk128 = -D_800EC2A0_player.unk60.vz * 16;
    D_800EC2A0_player.unk124 = 0xFFFE2000;
    D_800EC2A0_player.unk74 = D_800E53E0.unk19C;
    D_800EC2A0_player.unk60 = D_800EC2A0_player.unk74;
    func_8007B3D4(0);
}
