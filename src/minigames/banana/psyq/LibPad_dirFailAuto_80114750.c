#include "ctx.h"
#include "mini3_libpad.h"

extern void (*D_80118C04_padFuncClrInfo)(PadPort *);

// Psy-Q LIBPAD _dirFailAuto (0.99 op match to main 0x8002DD38).
void LibPad_dirFailAuto_80114750(PadPort *p) {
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
