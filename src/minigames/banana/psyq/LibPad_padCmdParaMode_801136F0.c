#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD _padCmdParaMode (main 0x8002D8E4 slot, after PADCMD_AF4): queues command 0x43 with one parameter.
void LibPad_padCmdParaMode_801136F0(PadPort *p, s8 mode) {
    p->cmd = 0x43;
    p->cmdData = &p->cmdParam;
    p->cmdParam = mode;
    p->cmdLen = 1;
}
