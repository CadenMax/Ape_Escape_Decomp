#include "ctx.h"

typedef struct StructEC2A0 {
    u8 pad0[0x5C];
    u16 unk5C;
    u16 unk5E;
} StructEC2A0;

typedef struct Struct53E0 {
    u8 pad0[0xA4];
    u16 unkA4;
    u8 padA6[0x170 - 0xA6];
    s32 unk170;
} Struct53E0;

extern StructEC2A0 D_800EC2A0_player;
extern Struct53E0 D_800E53E0;

s32 func_80065624(void) {
    u16 *ptr;

    ptr = *(u16 **)0x1F800048;
    if (D_800EC2A0_player.unk5C == ptr[(D_800EC2A0_player.unk5E & 0x7F) * 4] + 1) {
        if (((Struct53E0 *)((D_800E53E0.unk170 * 2) + (u8 *)&D_800E53E0))->unkA4 == 0x10) {
            return 1;
        }
    }
    return 0;
}
