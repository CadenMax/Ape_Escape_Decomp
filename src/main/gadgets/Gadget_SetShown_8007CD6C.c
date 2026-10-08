#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern void Player_GadgetSwitchGlow_8006CE40(void);

// Shows (1) or hides (0) the held gadget: stores it in gadgets+0xA3 and puffs effect 0x115 at the gadget (Player_GadgetSwitchGlow_8006CE40) when it changes; DashHoop_Update / MagicPunch_Update pass 0 in the states where Spike's hands are busy.
// No other code reads shown (Gadget_SetupOnRoomEnter only writes 1), so besides the store the only effect is the puff on a change.
void Gadget_SetShown_8007CD6C(s32 shown) {
    if (D_800F51E0_gadgets.shown != shown) {
        Player_GadgetSwitchGlow_8006CE40();
        D_800F51E0_gadgets.shown = shown;
    }
}
