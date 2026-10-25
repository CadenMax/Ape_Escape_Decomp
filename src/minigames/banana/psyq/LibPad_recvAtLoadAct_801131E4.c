#include "ctx.h"
typedef struct { u8 b[5]; } Mode;
typedef struct { u8 n; u8 pad[3]; u8 *data; } Act;
typedef struct {
    u16 *idTable; Mode *actInfo; Act *combInfo; u8 padC[0x3C - 0xC]; u8 *rxRaw; // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[0x46 - 0x40]; u8 step; u8 entryIndex; u8 combBytesLeft; u8 state; // port state; PadGetState returns it, but reports 2 and 3 as 1 and 6 as 4 in some cases
    u8 pad4A[0xE3 - 0x4A]; u8 idCount; u8 padE4[0xE9 - 0xE4]; u8 actCount; u8 combCount; // combination entries (PadInfoComb with a < 0)
} Port;
extern u8 *D_8011CB00_actDataCursor[];
// Psy-Q LIBPAD padcmd.obj, main's LIBPAD_PADCMD_4C4 slot (after PADCMD_41C, before _padSetActAlign): command-sequence step.
s32 LibPad_recvAtLoadAct_801131E4(Port *p) {
    Mode *m;
    Act *a;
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
        m->b[0] = p->rxRaw[4];
        m->b[1] = p->rxRaw[5] & 0x7F;
        m->b[2] = p->rxRaw[6];
        m->b[3] = p->rxRaw[7];
        { s32 t = p->rxRaw[5]; m->b[4] = t >> 7; }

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
            p->state = 6;
            p->step = 0xFE;
            return 0;
        }

        p->combBytesLeft = 0;
        // goto ret0 shares the return 0 above; a second return 0 here changes the code; needed for the byte match
        goto ret0;
    }

    return 1;
}
