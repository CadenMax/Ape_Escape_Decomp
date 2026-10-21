#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 Player_IsSwimming_80068BDC(void);

s32 Gadget_CanSwitch_80066FB0(void) {
    switch (D_800EC410_game.playerMode) {
    case 1:
    case 2:
    case 3:
    case 9:
    case 11:
        return 0;
    }

    return Player_IsSwimming_80068BDC() == 0;
}
