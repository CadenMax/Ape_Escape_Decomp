#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_B74 run, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: small command-setup helper.
void LibPad_cmdPadInfo_80113710(PadPort *p) {
    p->cmd = 0x45;
    p->cmdData = 0;
    p->cmdLen = 0;
}
