#include "ctx.h"
#include "game.h"

extern s16 D_800EC388_playerCookies;
extern u16 D_800AE9D0_rand1;
extern u8 D_800F5281_slingAmmoFlash;
extern Game D_800EC410_game;
extern void Items_Drop_80083B78(s32, s32, s32, s32);

void SpecterLand_Room56Boss_DropItem_8013DA54(s32 pos) {
    s32 item;

    item = 1;

    if (D_800EC388_playerCookies >= 3) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        if ((D_800AE9D0_rand1 >> 8) & 1) {
            item = 6;

            if (D_800EC410_game.slingFlashMax == D_800F5281_slingAmmoFlash) {
                item = 3;
            }
        }
    }

    Items_Drop_80083B78(item, pos, 3, 0);
}
