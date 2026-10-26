#include "ctx.h"
#include "mini3_libpad.h"
extern PadPort D_8011CBA0_padPortBufs[];
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_604: direct-port helper.
s32 LibPad_ptr2Port_80114388(PadPort *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == &D_8011CBA0_padPortBufs[i]) {
            return (i + 1) << 4;
        }
    }

    return 0xFF;
}
