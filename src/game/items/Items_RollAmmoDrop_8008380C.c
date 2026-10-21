#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern u32 D_800F5284_gadgetsOwned;

// Items_Drop reroll for rolled kind 7: 3 unless the Slingshot is owned (gadgets+0xA4 = D_800F5284_gadgetsOwned & 8, bit 3), else Slingshot special ammo 6 or 7 at random (D_800AE9D0_rand1 LCG).
s32 Items_RollAmmoDrop_8008380C(void) {
    s32 ret;
    u32 val;
    u8 bit;

    ret = 7;
    val = (D_800AE9D0_rand1 * 5) + 1;
    bit = (val >> 8) & 1;
    D_800AE9D0_rand1 = val;

    if (!(D_800F5284_gadgetsOwned & 8)) {
        return 3;
    }

    if (bit != 0) {
        ret = 6;
    }

    return ret;
}
