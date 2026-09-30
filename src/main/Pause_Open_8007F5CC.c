#include "ctx.h"

typedef struct Struct800BF034 {
    s8 state; // pause screen, see Pause_Run_8007FAB0
    s8 toGadgets; // open straight into gadget select
    s16 timer;
} Struct800BF034;

extern Struct800BF034 D_800BF034_pause;

extern void Pause_ResetCheat_8007F460(void);
extern void StageClock_Stop_8005DD58(void);

// Requests the pause screens. Game_InGame_8005BF90 calls it with 1 on Start (ring
// opens) and with 0xA on Select (straight into gadget select).
void Pause_Open_8007F5CC(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    D_800BF034_pause.toGadgets = 0;
    Pause_ResetCheat_8007F460();
    if (var_s0 != 1) {
        var_s0 = 1;
        D_800BF034_pause.toGadgets = 1;
        D_800BF034_pause.timer = var_s0;
    } else {
        D_800BF034_pause.timer = 0xF;
        StageClock_Stop_8005DD58();
    }
    D_800BF034_pause.state = var_s0;
}
