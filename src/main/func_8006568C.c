#include "ctx.h"

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u16 unk5E;
} StructEC2A0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} StructEntry8;

typedef struct {
    u8 pad0[0xA4];
    u16 unkA4[0x64];
    u8 pad1[4];
    s32 unk170;
} StructE53E0;

extern StructEC2A0 D_800EC2A0_player;
extern StructE53E0 D_800E53E0;

s32 func_8006568C(void) {
    StructEntry8 *tbl;
    StructE53E0 *p;

    tbl = *(StructEntry8 **)0x1F800048;
    if (D_800EC2A0_player.unk5C == tbl[D_800EC2A0_player.unk5E & 0x7F].unk0 + 1) {
        p = &D_800E53E0;
        if (*(u16 *)((u8 *)p + 0xA4 + (p->unk170 << 1)) == 0x20) {
            return 1;
        }
    }
    return 0;
}
