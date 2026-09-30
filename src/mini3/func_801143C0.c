#include "ctx.h"
extern u8 D_8011CBA0_padPortBufs[];
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_63C: direct-port helper.
u8 *func_801143C0(s32 arg0) {
    u8 *p = D_8011CBA0_padPortBufs;
    if (arg0 & 0xF0) {
        p += 0xF0;
    }
    return p;
}
