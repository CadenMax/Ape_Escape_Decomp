#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D2_rand2;
extern u8 D_800B2970_lifeDropCooldown;

// Item-drop reroll for rolled kind 2: returns 5 while D_800B2970_lifeDropCooldown is nonzero (it is set to 9 on a fresh roll and Items_Drop counts it down); on a fresh roll returns 5 with a chance that grows with D_800EC410_game.lives (capped at 10), else 2.
s32 Items_RollLifeDrop_80083860(void) {
    s32 ret;
    u16 rnd;
    u8 count;
    s32 lvl;
    s32 hp;

    ret = 2;
    rnd = (D_800AE9D2_rand2 * 5) + 1;
    count = ((((u32)rnd >> 8) * 25) >> 6) + 1;
    D_800AE9D2_rand2 = rnd;
    hp = D_800EC410_game.lives;

    if (D_800B2970_lifeDropCooldown != 0) {
        return 5;
    }

    D_800B2970_lifeDropCooldown = 9;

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
