// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80118C04_padFuncClrInfo
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as `void (*D_80118C04_padFuncClrInfo)()` (mini3_libpad.h declares `void (*D_80118C04_padFuncClrInfo)(PadPort
// *)`): the shipped code in this file needs it.
// step = command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
extern void (*D_80118C04_padFuncClrInfo)();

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
