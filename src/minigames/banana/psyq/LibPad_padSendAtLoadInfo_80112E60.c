// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_LibPad_cmdCombList_80113764
#define DECLARES_LibPad_cmdGetType_80113724
#define DECLARES_LibPad_cmdPadInfo_80113710
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as taking data as u8 (the definition takes s8): the shipped code in this file needs it.
void LibPad_cmdCombList_80113764(PadPort *port, u8 data);

// Declared as taking val as u8 (the definition takes s8): the shipped code in this file needs it.
void LibPad_cmdGetType_80113724(PadPort *p, u8 val);

// Declared as taking no arguments (the definition takes 1): the shipped code in this file needs it.
void LibPad_cmdPadInfo_80113710(void);

// Psy-Q LIBPAD _padSendAtLoadInfo, op-for-op twin of main/mini1/mini2.
void LibPad_padSendAtLoadInfo_80112E60(PadPort *p) {
    switch (p->step) {
    case 2:
        LibPad_cmdPadInfo_80113710();
        break;
    case 3:
        LibPad_cmdGetType_80113724(p, p->curExOffs);
        break;
    case 4:
        LibPad_cmdCombList_80113764(p, p->entryIndex);
        break;
    }
}
