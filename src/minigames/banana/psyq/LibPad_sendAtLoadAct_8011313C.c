#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x46];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 entryIndex;                      // index of the table entry being loaded within the current step (idTable / actInfo / combInfo); reset to 0 between steps
    u8 combBytesLeft;                   // bytes of the current combination entry still to copy (step 4 of LibPad_recvAtLoadAct_801131E4)
} Pad;

extern void LibPad_cmdGetType_80113724(Pad *, u8);
extern void LibPad_cmdActInfo_80113744(Pad *, u8);
extern void LibPad_cmdCombList_80113764(Pad *, u8);
extern void LibPad_cmdNext_80113784(Pad *);

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_41C (0x8002D1AC): command-sequence step.
void LibPad_sendAtLoadAct_8011313C(Pad *p) {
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
