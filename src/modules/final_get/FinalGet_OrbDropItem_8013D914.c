#include "ctx.h"
#include "game.h"

extern s16 D_800EC388_playerCookies;
extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_800F5281_slingAmmoFlash;
extern void Items_Drop_80083B78(s32, s32, s32, s32);

// D_800AF430_zakoHandlers[0x11] also holds 0x8013D914. That entry is Jungle River's ZakoAI_Type11_Update.
void FinalGet_OrbDropItem_8013D914(s32 pos) {
    s32 item;
    u32 rnd;

    item = 1;

    if (D_800EC388_playerCookies >= 3) {
        rnd = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = rnd;

        if ((rnd >> 8) & 1) {
            item = 6;

            if (D_800EC410_game.slingFlashMax == D_800F5281_slingAmmoFlash) {
                item = 3;
            }
        }
    }

    Items_Drop_80083B78(item, pos, 3, 0);
}
