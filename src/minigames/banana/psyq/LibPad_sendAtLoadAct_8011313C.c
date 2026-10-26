#include "ctx.h"
#include "mini3_libpad.h"

extern void LibPad_cmdGetType_80113724(PadPort *, u8);
extern void LibPad_cmdActInfo_80113744(PadPort *, u8);
extern void LibPad_cmdCombList_80113764(PadPort *, u8);
extern void LibPad_cmdNext_80113784(PadPort *);

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_41C (0x8002D1AC): command-sequence step.
void LibPad_sendAtLoadAct_8011313C(PadPort *p) {
    switch (p->step) {
    case 2:
        LibPad_cmdGetType_80113724(p, p->entryIndex);
        break;
    case 3:
        LibPad_cmdActInfo_80113744(p, p->entryIndex);
        break;
    case 4:
        if (p->combBytesLeft == 0) {
            LibPad_cmdCombList_80113764(p, p->entryIndex);
        } else {
            LibPad_cmdNext_80113784(p);
        }
        break;
    }
}
