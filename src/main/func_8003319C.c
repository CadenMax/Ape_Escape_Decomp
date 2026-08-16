#include "ctx.h"

typedef struct Struct800EC410 {
    u8 unk0[0x8174];
    u8 unk8174;
} Struct800EC410;

extern u8 D_800EC410[];

s32 func_8003319C(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        ((Struct800EC410 *)(D_800EC410 + i))->unk8174 = 0;
    }
}
