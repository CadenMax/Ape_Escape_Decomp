#include "ctx.h"
#include "player.h"

typedef struct {
    char pad0[0x8158];
    u16 unk8158;
    u16 unk815A;
} StructEC410;

extern Player D_800EC2A0_player;
extern StructEC410 D_800EC410;

s32 func_8007CAA8(s32 arg0) {
    u16 v;

    if (D_800EC2A0_player.cookies <= 0) {
        return 0;
    }
    if (D_800EC410.unk8158 == 5) {
        return 0;
    }
    if (D_800EC410.unk8158 == 6) {
        return 0;
    }
    if (D_800EC410.unk815A == 0xB) {
        return 0;
    }
    v = D_800EC2A0_player.state;
    if ((u32) (v - 0xE) < 2U) {
        return 0;
    }
    if ((u32) (v - 0x2F) < 2U) {
        return 0;
    }
    if ((u32) (v - 0x42) < 2U) {
        return 0;
    }
    return ((u32) (v - 0x1B) < 7U) ^ 1;
}
