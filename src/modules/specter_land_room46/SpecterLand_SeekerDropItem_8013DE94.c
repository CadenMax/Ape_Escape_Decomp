#include "ctx.h"
#include "game.h"

extern short D_800EC388_playerCookies;
extern unsigned short D_800AE9D0_rand1;
extern unsigned char D_800F5281_slingAmmoFlash;
extern Game D_800EC410_game;

extern void Items_Drop_80083B78(int, int, int, int);

void SpecterLand_SeekerDropItem_8013DE94(int pos) {
    int item;
    unsigned int temp;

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

    Items_Drop_80083B78(item, pos, 3, 0);
}
