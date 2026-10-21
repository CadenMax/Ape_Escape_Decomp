#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;

extern s32 Player_IsSwimming_80068BDC(void);
extern s32 Game_PlayerInControl_8005DCA8(void);

// True when the Monkey Radar (gadget 2) is held and its L2 close-up can be used
// (Game_PlayerInControl_8005DCA8, not swimming, inputLock != 0xB); never in rooms
// 0x58..0x62 (among them the Time Station hall 0x58 and the gadget training
// rooms 0x5C-0x62). The gadget help text: "Press L2 button for a close-up view"
// (PAL .bin 0xC9D5C).
s32 Radar_CloseUpAvailable_8004690C(void) {
    s32 ok;

    if ((u32) (D_800EC410_game.room - 0x58) < 0xBU) {
        return 0;
    }

    if (D_800EC410_game.inputLock == 0xB) {
        return 0;
    }

    if (Player_IsSwimming_80068BDC() != 0) {
        return 0;
    }

    ok = 0;

    if (D_800EC392_heldGadget == 2) {
        ok = Game_PlayerInControl_8005DCA8() != 0;
    }

    return ok;
}
