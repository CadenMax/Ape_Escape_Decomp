#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern void Sound_PlaySEAt_80087AF8(s32, s32);

s32 Mechanism_RandomSEUpdate_80141960(s32 arg0) {
    u32 rnd;

    if (D_800EC410_game.frame == (D_800EC410_game.frame / 10) * 10) {
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        Sound_PlaySEAt_80087AF8(((rnd >> 8) & 3) + 0xB6, arg0 + 8);
    }

    return 0;
}
