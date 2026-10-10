#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern void Player_GadgetSwitchGlow_8006CE40(void);

// Shows (1) or hides (0) the held gadget: stores it in gadgets+0xA3 and, when it changes, spawns effect 0x115 at Spike's body point (Player_GadgetSwitchGlow_8006CE40). Its callers MagicPunch_Update, DashHoop_Update and Radar_DrawGadget pass 0 in some player states (and skip drawing their gadget) and 1 otherwise.
// No other code reads shown (Gadget_SetupOnRoomEnter only writes 1), so besides the store the only effect is the puff on a change.
void Gadget_SetShown_8007CD6C(s32 shown) {
    if (D_800F51E0_gadgets.shown != shown) {
        Player_GadgetSwitchGlow_8006CE40();
        D_800F51E0_gadgets.shown = shown;
    }
}
