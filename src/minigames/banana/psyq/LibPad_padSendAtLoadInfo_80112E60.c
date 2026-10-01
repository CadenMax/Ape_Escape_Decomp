#include "ctx.h"

typedef struct Struct80112E60 {
    u8 pad0[0x46];
    u8 unk46;
    u8 unk47;
    u8 pad48[0xE4 - 0x48];
    u8 unkE4;
} Struct80112E60;

extern void LibPad_cmdPadInfo_80113710(void);
extern void LibPad_cmdGetType_80113724(void *, u8);
extern void LibPad_cmdCombList_80113764(void *, u8);

// Psy-Q LIBPAD _padSendAtLoadInfo, op-for-op twin of main/mini1/mini2.
void LibPad_padSendAtLoadInfo_80112E60(Struct80112E60 *p) {
    switch (p->unk46) {
    case 2:
        LibPad_cmdPadInfo_80113710();
        break;
    case 3:
        LibPad_cmdGetType_80113724(p, p->unkE4);
        break;
    case 4:
        LibPad_cmdCombList_80113764(p, p->unk47);
        break;
    }
}
