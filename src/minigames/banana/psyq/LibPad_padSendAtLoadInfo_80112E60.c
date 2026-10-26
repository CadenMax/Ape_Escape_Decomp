#include "ctx.h"
#include "mini3_libpad.h"

extern void LibPad_cmdPadInfo_80113710(void);
extern void LibPad_cmdGetType_80113724(void *, u8);
extern void LibPad_cmdCombList_80113764(void *, u8);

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
