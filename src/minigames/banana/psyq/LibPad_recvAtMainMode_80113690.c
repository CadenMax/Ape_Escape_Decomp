#include "ctx.h"
typedef struct { u8 pad[0x46]; u8 step; u8 pad47[0x53-0x47]; u8 unk53; } Port; // step = command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
extern void (*D_80118C04_padFuncClrInfo)();
// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_AF4: command-sequence step.
s32 LibPad_recvAtMainMode_80113690(Port *p) {
    if (p->unk53) {
        if (p->step == 2) {
            return 1;
        }

        p->step = 0xFE;
    } else {
        D_80118C04_padFuncClrInfo();
    }

    return 0;
}
