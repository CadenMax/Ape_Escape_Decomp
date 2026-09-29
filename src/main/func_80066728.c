#include "ctx.h"

typedef struct {
    u8 unk0[0xA4];
    u16 unkA4[0x64];
    u32 unk16C;
    s32 unk170;
    u8 unk174[0x28];
    u16 unk19C;
    u16 unk19E;
    u16 unk1A0;
} StructE53E0;

typedef struct {
    u8 unk0[0x74];
    u16 unk74;
    u16 unk76;
    u16 unk78;
} StructEC2A0;

extern StructE53E0 D_800E53E0;
extern StructEC2A0 D_800EC2A0_player;

void func_80066728(void) {
    u16 temp;

    temp = D_800E53E0.unkA4[D_800E53E0.unk170];
    if ((temp == 0x10) || (temp == 0x20)) {
        D_800EC2A0_player.unk76 = 0;
        D_800EC2A0_player.unk74 = D_800E53E0.unk19C;
        D_800EC2A0_player.unk78 = D_800E53E0.unk1A0;
    }
}
