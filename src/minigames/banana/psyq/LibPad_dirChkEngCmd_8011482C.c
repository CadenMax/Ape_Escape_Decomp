#include "ctx.h"

typedef struct Unk8011482C {
    u8 pad0[0x46];
    u8 unk46;
    u8 pad47[0xE6 - 0x47];
    u16 unkE6;
} Unk8011482C;

// Psy-Q LIBPAD padseqd.obj internal, same code as main's LIBPAD_PADSEQD_488: direct-mode sequence step.
s32 LibPad_dirChkEngCmd_8011482C(Unk8011482C *port) {
    if ((port->unkE6 == 0) || (port->unk46 != 0xFF)) {
        return 1;
    }
    return 0;
}
