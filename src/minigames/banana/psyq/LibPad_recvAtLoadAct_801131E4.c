#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 *D_8011CB00_actDataCursor[];

// Psy-Q LIBPAD padcmd.obj, main's LIBPAD_PADCMD_4C4 slot (after PADCMD_41C, before _padSetActAlign): command-sequence step.
s32 LibPad_recvAtLoadAct_801131E4(PadPort *p) {
    PadActInfo *m;
    PadCombEntry *a;
    u8 *src;
    s32 n;
    u8 *d;

    switch (p->step) {
    case 2:
        p->idTable[p->entryIndex] = (p->rxRaw[4] << 8) + p->rxRaw[5];

        if (++p->entryIndex < p->idCount) {
            return 0;
        }

        p->entryIndex = 0;
        break;
    case 3:
        m = &p->actInfo[p->entryIndex];
        m->func = p->rxRaw[4];
        m->sub = p->rxRaw[5] & 0x7F;
        m->size = p->rxRaw[6];
        m->curr = p->rxRaw[7];
        { s32 t = p->rxRaw[5]; m->sign = t >> 7; }

        if (++p->entryIndex < p->actCount) {
            return 0;
        }

        p->entryIndex = 0;
        p->combBytesLeft = 0;
        break;
    case 4:
        a = &p->combInfo[p->entryIndex];

        if (p->combBytesLeft == 0) {
            a->n = p->combBytesLeft = p->rxRaw[4];
            n = 3;
            src = p->rxRaw + 5;

            if (p->entryIndex == 0) {
                D_8011CB00_actDataCursor[0] = a->data = (u8 *)p->combInfo + p->combCount * 8;
            } else {
                D_8011CB00_actDataCursor[0] = a->data = a[-1].data + ((a[-1].n + 3) & ~3);
            }
        } else {
            n = 6;
            src = p->rxRaw + 2;
        }

        n--;
        while (n != -1) {
            if (p->combBytesLeft == 0) {
                break;
            }

            d = D_8011CB00_actDataCursor[0];
            *d = *src++;
            D_8011CB00_actDataCursor[0] = d + 1;
            p->combBytesLeft--;
            n--;
        }

        if (p->combBytesLeft != 0) {
        ret0:
            return 0;
        }

        if (++p->entryIndex >= p->combCount) {
            p->state = PadStateStable;
            p->step = 0xFE;
            return 0;
        }

        p->combBytesLeft = 0;
        // goto ret0 shares the return 0 above; a second return 0 here changes the code; needed for the byte match
        goto ret0;
    }

    return 1;
}
