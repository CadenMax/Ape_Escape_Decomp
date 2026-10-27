// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80118C1C_padFuncChkEng
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as `s32 (*D_80118C1C_padFuncChkEng)(PadPort *)` (mini3_libpad.h declares `void *D_80118C1C_padFuncChkEng`):
// the shipped code in this file needs it.
extern s32 (*D_80118C1C_padFuncChkEng)(PadPort *);

static void LibPad_sendAtActAlign_801134C0(PadPort *p);
static s32 LibPad_recvAtActAlign_801134DC(PadPort *p);

// Psy-Q LIBPAD _padSetActAlign, op-for-op twin of mini1/mini2.
s32 LibPad_padSetActAlign_80113458(PadPort *p, u8 *data) {
    if (D_80118C1C_padFuncChkEng(p) != 0) {
        return 0;
    }

    p->step = 1;
    p->sendFunc = LibPad_sendAtActAlign_801134C0;
    p->alignData = data;
    p->recvFunc = LibPad_recvAtActAlign_801134DC;
    return 1;
}

static void LibPad_sendAtActAlign_801134C0(PadPort *p) {
    p->cmd = 0x4D;
    p->cmdLen = 6;
    p->cmdData = p->alignData;
}

static s32 LibPad_recvAtActAlign_801134DC(PadPort *p) {
    s32 i, j, n, lim;
    u8 *s;

    i = 0;

    if (p->actCount != 0) {
    do {
        s = p->alignData;
        n = 0;

        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                n++;
            }
        }

        lim = p->actInfo[i].size;
        s = p->alignData;

        if (lim == 0) {
            lim = 1;
        }

        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                if (n < lim) {
                    p->actAlign[j] = 0xFF;
                    n--;
                } else {
                    p->actAlign[j] = i;
                }
            }
        }
    } while (++i < p->actCount);
    }

    p->step = 0xFE;
    return 0;
}
