#include "ctx.h"
typedef struct { u8 pad[0x46]; u8 unk46; u8 pad47[0x53-0x47]; u8 unk53; } Port;
extern void (*D_80118C04_padFuncClrInfo)();
// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_AF4: command-sequence step.
s32 LibPad_recvAtMainMode_80113690(Port *p) {
    if (p->unk53) {
        if (p->unk46 == 2) {
            return 1;
        }
        p->unk46 = 0xFE;
    } else {
        D_80118C04_padFuncClrInfo();
    }
    return 0;
}
