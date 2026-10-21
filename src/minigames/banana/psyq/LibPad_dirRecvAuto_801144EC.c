#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x14];
    void *sendFunc;                     // command-sequence send step
    s32 (*recvFunc)(struct Pad *);      // command-sequence receive step
    u8 pad1C[0x30 - 0x1C];
    u8 *recvBuf;                        // caller receive buffer (PadInitDirect argument)
    u8 pad34[0x36 - 0x34];
    u8 cmd;                             // pending command byte, 0 = plain read
    u8 lastCmd;                         // command just completed
    u8 pad38[0x3C - 0x38];
    u8 *rxRaw;                          // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[0x44 - 0x40];
    u8 rxCount;                         // bytes received this exchange (0xFF = none yet)
    u8 pad45;
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 entryIndex;                      // index of the table entry being loaded within the current step (idTable / actInfo / combInfo); reset to 0 between steps
    u8 pad48;
    u8 state;                           // port state; PadGetState returns it, but reports 2 and 3 as 1 and 6 as 4 in some cases
    u8 failCount;                       // consecutive failed exchanges
    u8 pad4B[0x50 - 0x4B];
    u8 unk50;
    u8 pad51[0xE8 - 0x51];
    u8 curId;                           // current terminal ID (InfoModeCurID)
} Pad;

extern void (*D_80118C04_padFuncClrInfo)(Pad *);
extern s32 LibPad_dirChkEngCmd_8011482C(Pad *);
extern s32 LibPad_padRecvAtLoadInfo_80112EE4(Pad *);

// Psy-Q LIBPAD padseqd.obj internal, a variant of main's LIBPAD_PADSEQD_144 (0.78 op match, not the same code): direct-mode sequence step.
void LibPad_dirRecvAuto_801144EC(Pad *p) {
    s32 old;
    s32 i;
    u32 r;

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
