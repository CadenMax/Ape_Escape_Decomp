// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_LibPad_cmdActInfo_80113744
#define DECLARES_LibPad_cmdCombList_80113764
#define DECLARES_LibPad_cmdGetType_80113724
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as taking data as u8 (the definition takes s8): the shipped code in this file needs it.
void LibPad_cmdActInfo_80113744(PadPort *port, u8 data);

// Declared as taking data as u8 (the definition takes s8): the shipped code in this file needs it.
void LibPad_cmdCombList_80113764(PadPort *port, u8 data);

// Declared as taking val as u8 (the definition takes s8): the shipped code in this file needs it.
void LibPad_cmdGetType_80113724(PadPort *p, u8 val);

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
