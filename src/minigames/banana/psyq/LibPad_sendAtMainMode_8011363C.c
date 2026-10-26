#include "ctx.h"
#include "mini3_libpad.h"
// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_AA0 but with cmd/cmdLen one byte lower in the port struct (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: command-sequence step.
void LibPad_sendAtMainMode_8011363C(PadPort *p) {
    s32 m = p->step;
    switch (m) {
    case 2:
        p->cmd = 0x44;
        p->cmdData = p->unk51;
        p->cmdLen = m;
        break;
    case 3:
        p->cmd = 0x4D;
        p->cmdData = p->actAlign;
        p->cmdLen = 6;
        break;
    }
}