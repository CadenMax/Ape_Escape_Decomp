#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_BC8 run, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: small command-setup helper.
void LibPad_cmdCombList_80113764(PadPort *port, s8 data) {
    port->cmd = 0x47;
    port->cmdData = &port->cmdParam;
    port->cmdParam = data;
    port->cmdLen = 1;
}
