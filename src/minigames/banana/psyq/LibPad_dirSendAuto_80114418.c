#include "ctx.h"
typedef struct Port {
    u8 pad0[0x14]; void (*sendFunc)(struct Port *); u8 pad18[0x3C - 0x18]; u8 *rxRaw; // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[0x46 - 0x40]; u8 step; u8 pad47[0xE8 - 0x47]; u8 curId; // current terminal ID (InfoModeCurID)
} Port;
extern void LibPad_padCmdParaMode_801136F0(Port *, s32);
extern void LibPad_padSendAtLoadInfo_80112E60(Port *);
// Psy-Q LIBPAD padseqd.obj, main's LIBPAD_PADSEQD_34 slot (after _padInitDirSeq): direct-mode sequence step. Name from the v4.3 LIBPAD symbols by slot: the offset matches but this build's code is 0xD4 bytes against 0x110 with a 0.66 op match, so this library version differs.
s32 LibPad_dirSendAuto_80114418(Port *p) {
    if (*p->rxRaw == 0xF3 && p->curId == 0) {
        LibPad_padCmdParaMode_801136F0(p, 0);
        return 0;
    }

    switch (p->step) {
    case 1:
        LibPad_padCmdParaMode_801136F0(p, 1);
        break;
    case 0xFE:
        LibPad_padCmdParaMode_801136F0(p, 0);
        break;
    case 0:
    case 0xFF:
        break;
    default:
        if (p->sendFunc) {
            p->sendFunc(p);
        } else {
            LibPad_padSendAtLoadInfo_80112E60(p);
        }
        break;
    }

    return 0;
}
