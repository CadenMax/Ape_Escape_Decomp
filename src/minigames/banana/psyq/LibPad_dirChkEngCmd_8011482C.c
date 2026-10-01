#include "ctx.h"

typedef struct Unk8011482C {
    u8 pad0[0x46];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 pad47[0xE6 - 0x47];
    u16 curExId;                        // current extended ID (InfoModeCurExID)
} Unk8011482C;

// Psy-Q LIBPAD padseqd.obj internal, same code as main's LIBPAD_PADSEQD_488: direct-mode sequence step.
s32 LibPad_dirChkEngCmd_8011482C(Unk8011482C *port) {
    if ((port->curExId == 0) || (port->step != 0xFF)) {
        return 1;
    }
    return 0;
}
