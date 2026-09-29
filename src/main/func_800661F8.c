#include "ctx.h"

typedef struct UnkStruct800E53E0 {
    u8 unk0[0x182];
    u16 unk182;
    u8 unk184[0x18];
    u16 unk19C;
    u16 unk19E;
    u16 unk1A0;
} UnkStruct800E53E0;

typedef struct UnkStruct800EC2A0 {
    u8 unk0[0x74];
    s16 unk74;
    s16 unk76;
    s16 unk78;
} UnkStruct800EC2A0;

extern UnkStruct800E53E0 D_800E53E0;
extern UnkStruct800EC2A0 D_800EC2A0_player;

void func_800661F8(void) {
    if (D_800E53E0.unk182 >= 0x41U) {
        D_800EC2A0_player.unk76 = 0;
        D_800EC2A0_player.unk74 = D_800E53E0.unk19C;
        D_800EC2A0_player.unk78 = D_800E53E0.unk1A0;
    }
}
