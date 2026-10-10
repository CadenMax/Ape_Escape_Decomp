#include "ctx.h"

typedef struct S_80113744 {
    s8 unk00[0x24];
    s8 cmdParam;                        // one-byte command parameter
    s8 pad25[0x7];
    void *cmdData;                      // command data
    s8 unk30[0x5];
    s8 cmdLen;                          // command data length
    s8 cmd;                             // pending command byte, 0 = plain read
} S_80113744;

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_BA8 run, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: small command-setup helper.
void LibPad_cmdActInfo_80113744(S_80113744 *port, s8 data) {
    port->cmd = 0x46;
    port->cmdData = &port->cmdParam;
    port->cmdParam = data;
    port->cmdLen = 1;
}
