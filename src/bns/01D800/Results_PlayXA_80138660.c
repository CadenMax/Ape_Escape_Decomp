#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 D_80139BBC;
extern void Cd_PlayXA_80011F6C(s32);

void Results_PlayXA_80138660(void) {
    s32 var_a0;

    if (D_800EC410_game.room == 0xFF) {
        Cd_PlayXA_80011F6C(0x17);
        return;
    }
    var_a0 = D_80139BBC;
    if (var_a0 != 0) {
        Cd_PlayXA_80011F6C(var_a0);
    }
}
