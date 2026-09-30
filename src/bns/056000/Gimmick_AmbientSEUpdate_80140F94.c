#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern void Sound_PlaySEAt_80087AF8(s32, s32);

// // Runs from the room 0x23 table entry whose init is the empty Gimmick_EmptyInit_80090F90.
s32 Gimmick_AmbientSEUpdate_80140F94(s32 arg0) {
    u32 temp;

    if (D_800EC410_game.frame % 10 == 0) {
        temp = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = temp;
        Sound_PlaySEAt_80087AF8(((temp >> 8) & 3) + 0xB6, arg0 + 8);
    }
    return 0;
}
