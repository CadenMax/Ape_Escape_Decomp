#include "ctx.h"

typedef struct {
    u8 unk_000[0x1A8];
    u8 unk_1A8[0x19];
    u8 unk_1C1[0x7A0 - 0x1C1];
} UnkStruct801399FC;

extern UnkStruct801399FC D_800E1940_cardFile[];

s32 MemCard_SlotLastLevel_801399FC(s32 arg0) {
    s32 ret;
    s32 i;

    ret = 1;
    for (i = 0; i < 0x19; i++) {
        if (D_800E1940_cardFile[arg0].unk_1A8[i] != 0) {
            ret = i;
        }
    }
    return ret;
}
