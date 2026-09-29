#include "ctx.h"

typedef struct Unk800EC2A0 {
    u8 pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x74 - 0x66];
    s16 unk74;
    s16 unk76;
    s16 unk78;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;

s32 func_80064D28(void) {
    s32 var_v0;

    var_v0 = ((D_800EC2A0_player.unk60 * D_800EC2A0_player.unk74) + (D_800EC2A0_player.unk64 * D_800EC2A0_player.unk78)) / 4096;
    return var_v0 >= 0xDDC;
}
