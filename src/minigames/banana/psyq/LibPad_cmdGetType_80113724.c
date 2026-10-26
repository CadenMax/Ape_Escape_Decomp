#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_B88 run, with cmd/cmdLen one byte lower (0x36/0x35 vs main's 0x37/0x36): small command-setup helper.
void LibPad_cmdGetType_80113724(PadPort *p, s8 val) {
    p->cmd = 0x4C;
    p->cmdData = &p->cmdParam;
    p->cmdParam = val;
    p->cmdLen = 1;
}
