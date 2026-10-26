#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD _padSendAtLoadInfo, op-for-op twin of main/mini1/mini2.
void LibPad_padSendAtLoadInfo_80112E60(PadPort *p) {
    switch (p->step) {
    case 2:
        // Called through a cast where the bytes need it: it passes no arguments to a function that takes 1.
        ((void (*)(void))LibPad_cmdPadInfo_80113710)();
        break;
    case 3:
        // Called through a cast where the bytes need it: it passes u8 where the function takes s8.
        ((void (*)(PadPort *, u8))LibPad_cmdGetType_80113724)(p, p->curExOffs);
        break;
    case 4:
        // Called through a cast where the bytes need it: it passes u8 where the function takes s8.
        ((void (*)(PadPort *, u8))LibPad_cmdCombList_80113764)(p, p->entryIndex);
        break;
    }
}
