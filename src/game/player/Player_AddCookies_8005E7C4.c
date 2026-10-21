#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void Hud_ShowCookies_8005E45C(s32);

void Player_AddCookies_8005E7C4(s32 n) {
    s32 total;

    total = D_800EC2A0_player.cookies + n;
    Hud_ShowCookies_8005E45C(1);

    if (total < 6) {
        D_800EC2A0_player.cookies = total;
        return;
    }

    D_800EC2A0_player.cookies = 5;
}
