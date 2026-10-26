#include "ctx.h"
#include "mini3_libpad.h"
// command just completed
// Psy-Q LIBPAD padportd.obj internal, same logic as main's LIBPAD_PADPORTD_2BC, with the port-struct byte fields one lower (0x36/0x37 vs main's 0x37/0x38), a different LIBPAD build: direct-port helper.
void LibPad_dirClrCmdNo_80114040(PadPort *p) {
    u8 t = p->cmd;
    p->cmd = 0;
    p->lastCmd = t;
}
