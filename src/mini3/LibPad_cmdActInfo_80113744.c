#include "ctx.h"

typedef struct S_80113744 {
    s8 unk00[0x24];
    s8 unk24;
    s8 pad25[0x7];
    void *unk2C;
    s8 unk30[0x5];
    s8 unk35;
    s8 unk36;
} S_80113744;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_BA8 run: small command-setup helper.
void LibPad_cmdActInfo_80113744(S_80113744 *port, s8 data) {
    port->unk36 = 0x46;
    port->unk2C = &port->unk24;
    port->unk24 = data;
    port->unk35 = 1;
}
