#include "ctx.h"
typedef struct Port {
    u8 pad0[0x14]; void (*unk14)(struct Port *); u8 pad18[0x3C - 0x18]; u8 *unk3C;
    u8 pad40[0x46 - 0x40]; u8 unk46; u8 pad47[0xE8 - 0x47]; u8 unkE8;
} Port;
extern void LibPad_padCmdParaMode_801136F0(Port *, s32);
extern void LibPad_padSendAtLoadInfo_80112E60(Port *);
// Psy-Q LIBPAD padseqd.obj, main's LIBPAD_PADSEQD_34 slot (after _padInitDirSeq): direct-mode sequence step. Name from the v4.3 LIBPAD symbols by slot: the offset matches but this build's code is only ~51% similar and 0xD4 bytes against 0x100, so this library version differs.
s32 LibPad_dirSendAuto_80114418(Port *p) {
    if (*p->unk3C == 0xF3 && p->unkE8 == 0) {
        LibPad_padCmdParaMode_801136F0(p, 0);
        return 0;
    }
    switch (p->unk46) {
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
        if (p->unk14) {
            p->unk14(p);
        } else {
            LibPad_padSendAtLoadInfo_80112E60(p);
        }
        break;
    }
    return 0;
}
