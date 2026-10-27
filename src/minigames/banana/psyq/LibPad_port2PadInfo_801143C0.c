// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8011CBA0_padPortBufs
#include "ctx.h"

// Declared as `u8 D_8011CBA0_padPortBufs[2][0xF0]` (mini3_libpad.h declares `PadPort D_8011CBA0_padPortBufs[]`): the
// shipped code in this file needs it.
extern u8 D_8011CBA0_padPortBufs[2][0xF0];

// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_63C: direct-port helper.
u8 *LibPad_port2PadInfo_801143C0(s32 port) {
    u8 *p = D_8011CBA0_padPortBufs[0];

    if (port & 0xF0) {
        p += sizeof(D_8011CBA0_padPortBufs[0]);
    }

    return p;
}
