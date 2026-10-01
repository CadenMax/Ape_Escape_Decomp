#include "ctx.h"

typedef struct Struct80112E60 {
    u8 pad0[0x46];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 entryIndex;                      // index of the table entry being loaded within the current step (idTable / actInfo / combInfo); reset to 0 between steps
    u8 pad48[0xE4 - 0x48];
    u8 curExOffs;                       // current mode offset (InfoModeCurExOffs)
} Struct80112E60;

extern void LibPad_cmdPadInfo_80113710(void);
extern void LibPad_cmdGetType_80113724(void *, u8);
extern void LibPad_cmdCombList_80113764(void *, u8);

// Psy-Q LIBPAD _padSendAtLoadInfo, op-for-op twin of main/mini1/mini2.
void LibPad_padSendAtLoadInfo_80112E60(Struct80112E60 *p) {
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
