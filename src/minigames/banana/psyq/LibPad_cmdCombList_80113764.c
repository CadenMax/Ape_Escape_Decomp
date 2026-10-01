#include "ctx.h"

typedef struct S_80113764 {
    s8 unk00[0x24];
    s8 unk24;
    s8 pad25[0x7];
    void *unk2C;
    s8 pad30[0x5];
    s8 unk35;
    s8 unk36;
} S_80113764;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_BC8 run: small command-setup helper.
void LibPad_cmdCombList_80113764(S_80113764 *port, s8 data) {
    port->unk36 = 0x47;
    port->unk2C = &port->unk24;
    port->unk24 = data;
    port->unk35 = 1;
}
