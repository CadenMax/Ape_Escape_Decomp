#include "ctx.h"

typedef struct Unk800EC410 {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0x2A];
    u16 unk815A;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern s8 D_800EC392_heldGadget;

extern s32 func_80068BDC(void);
extern s32 func_8005DCA8(void);

s32 func_8004690C(void) {
    s32 var_a0;

    if ((u32) (D_800EC410.unk812E - 0x58) < 0xBU) {
        return 0;
    }
    if (D_800EC410.unk815A == 0xB) {
        return 0;
    }
    if (func_80068BDC() != 0) {
        return 0;
    }
    var_a0 = 0;
    if (D_800EC392_heldGadget == 2) {
        var_a0 = func_8005DCA8() != 0;
    }
    return var_a0;
}
