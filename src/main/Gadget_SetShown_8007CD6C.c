#include "ctx.h"

typedef struct Struct800F51E0 {
    u8 pad0[0xA3];
    u8 unkA3;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern void Player_GadgetPuff_8006CE40(void);

// // Shows (1) or hides (0) the held gadget: stores it in gadgets+0xA3 and puffs effect 0x115 at the gadget (func_8006CE40) when it changes; DashHoop_Update / MagicPunch_Update pass 0 in the states where Spike's hands are busy.
void Gadget_SetShown_8007CD6C(s32 arg0) {
    if (D_800F51E0_gadgets.unkA3 != arg0) {
        Player_GadgetPuff_8006CE40();
        D_800F51E0_gadgets.unkA3 = arg0;
    }
}
