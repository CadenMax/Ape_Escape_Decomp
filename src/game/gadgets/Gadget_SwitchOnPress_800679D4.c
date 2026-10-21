#include "ctx.h"
#include "gadget.h"

extern s32 Gadget_CanSwitch_80066FB0(void);
extern s32 Gadget_Switch_8007ACC4(s32, s32, s32);
extern s8 D_800EC392_heldGadget;
extern Gadgets D_800F51E0_gadgets;

s32 Gadget_SwitchOnPress_800679D4(void) {
    s32 *hw;
    s32 flags;
    s32 idx;
    s32 mode;
    s32 val;

    hw = (s32 *)0x1F800000;

    if (Gadget_CanSwitch_80066FB0() != 0) {
        flags = hw[0x16] & hw[0x15];
        mode = D_800EC392_heldGadget;
        idx = -1;

        if (flags & 0x10) {
            idx = 0;
        }

        if (flags & 0x80) {
            idx = 1;
        }

        if (flags & 0x20) {
            idx = 2;
        }

        if (flags & 0x40) {
            idx = 3;
        }

        if (idx < 0) {
            return 0;
        }

        val = D_800F51E0_gadgets.buttons[idx];
        if (val < 0) {
            return 0;
        }

        return Gadget_Switch_8007ACC4(val, mode, idx);
    }
}
