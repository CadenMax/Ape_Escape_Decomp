#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;

extern s32 Player_IsSwimming_80068BDC(void);
extern s32 Game_PlayerInControl_8005DCA8(void);

// True when the Monkey Radar (gadget 2) is held and its L1 close-up can be used
// (Game_PlayerInControl_8005DCA8); never in the Time Station rooms 0x58..0x62. The gadget help
// text: "The Monkey Radar tracks down those pesky monkeys, Press L1 button for a
// close-up view".
s32 Radar_CloseUpAvailable_8004690C(void) {
    s32 var_a0;

    if ((u32) (D_800EC410_game.room - 0x58) < 0xBU) {
        return 0;
    }
    if (D_800EC410_game.unk815A == 0xB) {
        return 0;
    }
    if (Player_IsSwimming_80068BDC() != 0) {
        return 0;
    }
    var_a0 = 0;
    if (D_800EC392_heldGadget == 2) {
        var_a0 = Game_PlayerInControl_8005DCA8() != 0;
    }
    return var_a0;
}
