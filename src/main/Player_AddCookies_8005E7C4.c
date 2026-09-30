#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void Hud_ShowCookies_8005E45C(s32);

void Player_AddCookies_8005E7C4(s32 arg0) {
    s32 temp;

    temp = D_800EC2A0_player.cookies + arg0;
    Hud_ShowCookies_8005E45C(1);
    if (temp < 6) {
        D_800EC2A0_player.cookies = temp;
        return;
    }
    D_800EC2A0_player.cookies = 5;
}
