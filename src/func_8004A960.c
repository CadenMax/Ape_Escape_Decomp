#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0x8158 - 0x8130];
    u16 unk8158;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

s32 func_8004A960(void) {
    s32 ret;
    u32 tmp;

    ret = 0;
    if (D_800EC410.unk8158 == 2) {
        tmp = D_800EC410.unk812E - 0x48;
        ret = tmp < 5U;
    }
    return ret;
}
