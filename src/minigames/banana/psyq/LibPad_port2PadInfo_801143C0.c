#include "ctx.h"
extern u8 D_8011CBA0_padPortBufs[];
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_63C: direct-port helper.
u8 *LibPad_port2PadInfo_801143C0(s32 port) {
    u8 *p = D_8011CBA0_padPortBufs;

    if (port & 0xF0) {
        p += 0xF0;
    }

    return p;
}
