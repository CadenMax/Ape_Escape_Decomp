#include "ctx.h"
#include "mini3_libpad.h"

extern void (*D_80118C04_padFuncClrInfo)(PadPort *);
extern s32 LibPad_dirChkEngCmd_8011482C(PadPort *);
extern s32 LibPad_padRecvAtLoadInfo_80112EE4(PadPort *);

// Psy-Q LIBPAD padseqd.obj internal, a variant of main's LIBPAD_PADSEQD_144 (0.78 op match, not the same code): direct-mode sequence step.
void LibPad_dirRecvAuto_801144EC(PadPort *p) {
    s32 old;
    s32 i;

    old = p->curId;

    if ((p->curId = p->rxRaw[0] >> 4) == 0xF) {
        p->curId = old;
    } else {
        p->recvBuf[0] = 0;
        p->recvBuf[1] = p->rxRaw[0];

        for (i = 2; i < p->rxCount; i++) {
            p->recvBuf[i] = p->rxRaw[i];
        }
    }

    if ((p->rxRaw[1] == 0 && (p->step != 1 || p->sendFunc != 0) && p->unk50 == 0) ||
        (LibPad_dirChkEngCmd_8011482C(p) == 0 && p->lastCmd == 0 && p->failCount == 0 && p->curId != old)) {
        D_80118C04_padFuncClrInfo(p);
    }

    p->failCount = 0;

    if ((u8)(p->step - 2) < 0xFC && p->rxRaw[0] != 0xF3) {
        D_80118C04_padFuncClrInfo(p);
    }

    if (p->step == 0 || p->step == 0xFF || p->cmd != 0) {
        switch (p->step) {
        case 0:
            if (p->curId == 0) {
                break;
            }

            p->state = 1;
            p->step++;
            break;
        case 1:
            p->entryIndex = 0;
            p->step++;
            break;
        case 0xFE:
            { s32 v = 0xFF; p->step = v; }

            break;
        case 0xFF:
            break;
        default:
            if (p->recvFunc != 0) { p->step += p->recvFunc(p); } else { p->step += LibPad_padRecvAtLoadInfo_80112EE4(p); }

            break;
        }
    }
}
