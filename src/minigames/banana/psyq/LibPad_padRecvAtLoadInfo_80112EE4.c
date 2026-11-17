// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_LibPad_padGetActSize_80113030
#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"

// Kept view of PadPort (include/mini3_libpad.h): here rxRaw is volatile, which the bytes need (it is loaded again
// after every store); PadPort's is not.
typedef struct Pad {
    u8 pad0[0x3C];
    u8 * volatile rxRaw;                // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[0x46 - 0x40];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 entryIndex;                      // index of the table entry being loaded within the current step (idTable / actInfo / combInfo); reset to 0 between steps
    u8 unk48;
    u8 state;                           // port state, PadState* (PadGetState returns it; mini3_libpad.h)
    u8 pad4A[0x63 - 0x4A];
    u8 unk63[0xE3 - 0x63];
    u8 idCount;                         // entries in idTable (PadInfoMode InfoModeIdTable, b < 0)
    u8 curExOffs;                       // current mode offset (InfoModeCurExOffs)
    u8 padE5;
    u16 curExId;                        // current extended ID (InfoModeCurExID)
    u8 padE8;
    u8 actCount;                        // actuators (PadInfoAct with act < 0)
    u8 combCount;                       // combination entries (PadInfoComb with a < 0)
    u8 padEB;
    s32 combSize;                       // bytes the combination lists need
} Pad;

// Declared as returning s32 and taking p as Pad * (the definition returns u8 * and takes PadPort *): the shipped code
// in this file needs it.
s32 LibPad_padGetActSize_80113030(Pad *p);

extern void _padLoadActInfo(Pad *, u8 *);

// Psy-Q LIBPAD _padRecvAtLoadInfo (main 0x8002CE30 slot, between _padSendAtLoadInfo and _padGetActSize): stores the counts (ids, actuators, combinations), the current ExID and the combination sizes from the pad's answers (steps 2-4); after the last combination entry calls _padLoadActInfo when the size is at most 0x80.
s32 LibPad_padRecvAtLoadInfo_80112EE4(Pad *p) {
    u8 *q;

    switch (p->step) {
    case 2:
        p->idCount = p->rxRaw[3];
        p->curExOffs = p->rxRaw[4];
        p->curExId = 0;
        p->actCount = p->rxRaw[5];
        p->combCount = p->rxRaw[6];
        p->combSize = 0;
        break;
    case 3:
        q = p->rxRaw;
        p->curExId = (q[4] << 8) + q[5];
        p->entryIndex = 0;
        break;
    case 4:
        p->combSize += ((p->rxRaw[4] + 3) & ~3) + 8;

        if (++p->entryIndex < p->combCount) {
            return 0;
        }

        if (LibPad_padGetActSize_80113030(p) > 0x80) {
            p->step = 0xFE;
            p->state = PadStateFindCTP1;
        } else {
            p->step = 0xFF;
            _padLoadActInfo(p, p->unk63);
            p->step = 2;
        }

        return 0;
    }

    return 1;
}
