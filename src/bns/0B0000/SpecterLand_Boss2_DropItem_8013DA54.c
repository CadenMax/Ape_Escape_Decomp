#include "ctx.h"
#include "game.h"

extern s16 D_800EC388_playerCookies;
extern u16 D_800AE9D0_rand1;
extern u8 D_800F5281_slingAmmoA;
extern Game D_800EC410_game;
extern void Items_Drop_80083B78(s32, s32, s32, s32);

void SpecterLand_Boss2_DropItem_8013DA54(s32 arg0) {
    s32 var_a2;

    var_a2 = 1;
    if (D_800EC388_playerCookies >= 3) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        if ((D_800AE9D0_rand1 >> 8) & 1) {
            var_a2 = 6;
            if (D_800EC410_game.unk815C == D_800F5281_slingAmmoA) {
                var_a2 = 3;
            }
        }
    }
    Items_Drop_80083B78(var_a2, arg0, 3, 0);
}
