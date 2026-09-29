#include "ctx.h"

typedef struct {
    u8 pad0[0x8134];
    u8 unk8134;
} Struct800EC410;

typedef struct {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x10];
    s32 unk70;
} Struct800EC2A0;

extern Struct800EC410 D_800EC410;
extern Struct800EC2A0 D_800EC2A0_player;

s32 func_8005DCA8(void) {
    if ((u32) (D_800EC410.unk8134 - 3) < 3U) {
        if ((D_800EC2A0_player.unk5E != 0x23) && (D_800EC2A0_player.unk5E != 0x4A) &&
            (D_800EC2A0_player.unk5E != 0x2D) && ((D_800EC2A0_player.unk70 & 0xF0) != 0xE0)) {
            return 1;
        }
    }
    return 0;
}
