#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 pad[0x8144];
    u16 unk8144;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern u16 D_800AE9D2;
extern u8 D_800B2970;

s32 func_80083860(void) {
    s32 ret;
    u16 rnd;
    u8 count;
    s32 lvl;
    s32 hp;

    ret = 2;
    rnd = (D_800AE9D2 * 5) + 1;
    count = ((((u32)rnd >> 8) * 25) >> 6) + 1;
    D_800AE9D2 = rnd;
    hp = D_800EC410.unk8144;
    if (D_800B2970 != 0) {
        return 5;
    }
    D_800B2970 = 9;
    if (hp > 0) {
        lvl = 10;
        if (hp < 11) {
            lvl = hp;
        }
    } else {
        lvl = 1;
    }
    if (count < (lvl - 1) * 10) {
        ret = 5;
    }
    return ret;
}
