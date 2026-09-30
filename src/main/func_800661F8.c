#include "ctx.h"
#include "player.h"

typedef struct UnkStruct800E53E0 {
    u8 unk0[0x182];
    u16 unk182;
    u8 unk184[0x18];
    u16 unk19C;
    u16 unk19E;
    u16 unk1A0;
} UnkStruct800E53E0;

extern UnkStruct800E53E0 D_800E53E0;
extern Player D_800EC2A0_player;

void func_800661F8(void) {
    if (D_800E53E0.unk182 >= 0x41U) {
        D_800EC2A0_player.unk74.vy = 0;
        D_800EC2A0_player.unk74.vx = D_800E53E0.unk19C;
        D_800EC2A0_player.unk74.vz = D_800E53E0.unk1A0;
    }
}
