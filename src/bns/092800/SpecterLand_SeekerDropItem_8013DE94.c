#include "ctx.h"
#include "game.h"

extern short D_800EC388_playerCookies;
extern unsigned short D_800AE9D0_rand1;
extern unsigned char D_800F5281_slingAmmoA;
extern Game D_800EC410_game;

extern void Items_Drop_80083B78(int, int, int, int);

void SpecterLand_SeekerDropItem_8013DE94(int arg0) {
    int var_a2;
    unsigned int temp;

    var_a2 = 1;
    if (D_800EC388_playerCookies >= 3) {
        temp = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = temp;
        if ((temp >> 8) & 1) {
            var_a2 = 6;
            if (D_800EC410_game.unk815C == D_800F5281_slingAmmoA) {
                var_a2 = 3;
            }
        }
    }
    Items_Drop_80083B78(var_a2, arg0, 3, 0);
}
