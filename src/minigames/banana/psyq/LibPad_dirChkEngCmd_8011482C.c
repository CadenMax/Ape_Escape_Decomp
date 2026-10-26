#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padseqd.obj internal, same code as main's LIBPAD_PADSEQD_488: returns 1 (busy) when curExId is 0 or the command sequence has not reached step 0xFF, else 0. Installed as D_80118C1C_padFuncChkEng by LibPad_padInitDirSeq_801143E4.
s32 LibPad_dirChkEngCmd_8011482C(PadPort *port) {
    if ((port->curExId == 0) || (port->step != 0xFF)) {
        return 1;
    }

    return 0;
}
