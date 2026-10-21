#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x30];
    u8 *recvBuf;                        // caller receive buffer (PadInitDirect argument)
    u8 pad34[0x3C - 0x34];
    u8 *rxRaw;                          // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[0x46 - 0x40];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 pad47[2];
    u8 state;                           // port state; PadGetState returns it, but reports 2 and 3 as 1 and 6 as 4 in some cases
    u8 failCount;                       // consecutive failed exchanges
    u8 pad4B;
    s32 failTotal;                      // failed exchanges ever (PadInfoMode 100)
    u8 pad50[0xE8 - 0x50];
    u8 curId;                           // current terminal ID (InfoModeCurID)
} Pad;

extern void (*D_80118C04_padFuncClrInfo)(Pad *);

// Psy-Q LIBPAD _dirFailAuto (0.99 op match to main 0x8002DD38).
void LibPad_dirFailAuto_80114750(Pad *p) {
    p->failTotal++;

    if (p->step != 0) {
        if (p->step == 1) {
            if (p->failCount < 2) {
                p->failCount++;
                return;
            }

            p->state = 2;
            p->step = 0xFF;
            return;
        }

        if (p->failCount < 4) {
            p->failCount++;
            return;
        }

        if (p->state != 0) {
            D_80118C04_padFuncClrInfo(p);
        }
    }

    if (*p->rxRaw != 0xF3) {
        *p->recvBuf = 0xFF;
        p->recvBuf[1] = 0;
        p->curId = 0;
    }
}
