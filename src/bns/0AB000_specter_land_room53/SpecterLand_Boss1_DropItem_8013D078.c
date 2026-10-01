#include "ctx.h"
#include "game.h"

extern s16 D_800EC388_playerCookies;
extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_800F5281_slingAmmoFlash;
extern void Items_Drop_80083B78(s32, s32, s32, s32);

void SpecterLand_Boss1_DropItem_8013D078(s32 arg0) {
    s32 item;
    u16 temp;

    item = 1;
    if (D_800EC388_playerCookies >= 3) {
        temp = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = temp;
        if ((temp >> 8) & 1) {
            item = 6;
            if (D_800EC410_game.slingFlashMax == D_800F5281_slingAmmoFlash) {
                item = 3;
            }
        }
    }
    Items_Drop_80083B78(item, arg0, 3, 0);
}
