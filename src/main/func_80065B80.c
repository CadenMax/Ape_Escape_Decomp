#include "ctx.h"

typedef struct UnkStruct800EC2A0 {
    u8 pad0[0x70];
    u32 unk70;
    u8 pad74[0xE8 - 0x74];
    s16 unkE8;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;

s32 func_80065B80(void) {
    u32 ret;

    ret = 0;
    if (D_800EC2A0_player.unkE8 <= 0) {
        ret = ret < ((D_800EC2A0_player.unk70 & 0xF0) ^ 0xE0);
    }
    return ret;
}
