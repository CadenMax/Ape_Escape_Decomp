#include "ctx.h"

typedef struct Struct800EC2A0 {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x13C - 0x2C];
    s16 unk13C;
} Struct800EC2A0;

extern u8 D_800BAE3B;
extern Struct800EC2A0 D_800EC2A0_player;

s32 func_8006BA58(void) {
    s32 var_v1;

    var_v1 = 0;
    if (D_800BAE3B != 0) {
        var_v1 = D_800EC2A0_player.unk28 - 0x100;
        var_v1 = D_800EC2A0_player.unk13C < var_v1;
    }
    return var_v1;
}
