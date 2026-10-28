#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_AF4: command-sequence step.
s32 LibPad_recvAtMainMode_80113690(PadPort *p) {
    if (p->unk51[2]) {
        if (p->step == 2) {
            return 1;
        }

        p->step = 0xFE;
    } else {
        D_80118C04_padFuncClrInfo();
    }

    return 0;
}
