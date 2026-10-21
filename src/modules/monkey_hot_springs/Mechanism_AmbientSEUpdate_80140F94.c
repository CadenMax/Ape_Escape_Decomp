#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern void Sound_PlaySEAt_80087AF8(s32, s32);

// Runs from the room 0x23 table entry whose init is the empty Mechanism_EmptyInit_80090F90.
s32 Mechanism_AmbientSEUpdate_80140F94(s32 ent) {
    u32 rnd;

    if (D_800EC410_game.frame % 10 == 0) {
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        Sound_PlaySEAt_80087AF8(((rnd >> 8) & 3) + 0xB6, ent + 8);
    }

    return 0;
}
