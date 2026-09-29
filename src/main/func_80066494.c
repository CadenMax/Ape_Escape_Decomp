#include "ctx.h"

typedef struct { u8 b[8]; } Blob8;

typedef union {
    s16 h[4];
    Blob8 blob;
} Vec8;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x34];
    Vec8 unk60;
    u8 pad68[0xC];
    Vec8 unk74;
    u8 pad7C[0x9C];
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x19C];
    Vec8 unk19C;
} Struct800E53E0;

extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;
extern void func_8007B3D4(s32 arg0);

void func_80066494(void) {
    Struct800E53E0 *src = &D_800E53E0;

    D_800EC2A0_player.unk124 = 0;
    D_800EC2A0_player.unk118 = 0;
    D_800EC2A0_player.unk28 += 0x10;
    D_800EC2A0_player.unk120 = D_800EC2A0_player.unk60.h[0] * 16;
    D_800EC2A0_player.unk128 = D_800EC2A0_player.unk60.h[2] * 16;
    D_800EC2A0_player.unk74 = src->unk19C;
    D_800EC2A0_player.unk60 = D_800EC2A0_player.unk74;
    func_8007B3D4(0);
}
