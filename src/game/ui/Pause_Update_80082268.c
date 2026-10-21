#include "ctx.h"

extern void Gfx_WaitFlip_8005DEBC(void);
extern void Gadget_StopSounds_8007A1E0(s32);
extern s32 Pause_Run_8007FAB0(void);
extern s8 D_800BF034_pause;
extern s8 D_800EC392_heldGadget;

// Called by Game_InGame_8005BF90 on every frame that is not an exit (transitionReq 6); when a pause was requested
// (state 1, set by Pause_Open) it runs the pause screens and returns their
// result, otherwise 0.
s32 Pause_Update_80082268(void) {
    if (D_800BF034_pause != 0) {
        if (D_800BF034_pause == 1) {
            Gfx_WaitFlip_8005DEBC();
            Gadget_StopSounds_8007A1E0(D_800EC392_heldGadget);
            return Pause_Run_8007FAB0();
        }

        return 0;
    }

    return 0;
}
