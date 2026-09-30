#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern u16 D_800AE9D0;
extern void Sound_PlaySEAt_80087AF8(s32, s32);

s32 Gimmick_RandomSEUpdate_80141960(s32 arg0) {
    u32 temp;

    if (D_800EC410.frame == (D_800EC410.frame / 10) * 10) {
        temp = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = temp;
        Sound_PlaySEAt_80087AF8(((temp >> 8) & 3) + 0xB6, arg0 + 8);
    }
    return 0;
}
