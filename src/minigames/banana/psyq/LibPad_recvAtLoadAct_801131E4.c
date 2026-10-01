#include "ctx.h"
typedef struct { u8 b[5]; } Mode;
typedef struct { u8 n; u8 pad[3]; u8 *data; } Act;
typedef struct {
    u16 *unk0; Mode *unk4; Act *unk8; u8 padC[0x3C - 0xC]; u8 *unk3C;
    u8 pad40[0x46 - 0x40]; u8 unk46; u8 unk47; u8 unk48; u8 unk49;
    u8 pad4A[0xE3 - 0x4A]; u8 unkE3; u8 padE4[0xE9 - 0xE4]; u8 unkE9; u8 unkEA;
} Port;
extern u8 *D_8011CB00_dst[];
// Psy-Q LIBPAD padcmd.obj, main's LIBPAD_PADCMD_4C4 slot (after PADCMD_41C, before _padLoadActInfo/_padSetActAlign): command-sequence step.
s32 LibPad_recvAtLoadAct_801131E4(Port *p) {
    Mode *m;
    Act *a;
    u8 *src;
    s32 n;
    u8 **pp;
    u8 *d;
    switch (p->unk46) {
    case 2:
        p->unk0[p->unk47] = (p->unk3C[4] << 8) + p->unk3C[5];
        if (++p->unk47 < p->unkE3) {
            return 0;
        }
        p->unk47 = 0;
        break;
    case 3:
        m = &p->unk4[p->unk47];
        m->b[0] = p->unk3C[4];
        m->b[1] = p->unk3C[5] & 0x7F;
        m->b[2] = p->unk3C[6];
        m->b[3] = p->unk3C[7];
        { s32 t = p->unk3C[5]; m->b[4] = t >> 7; }
        if (++p->unk47 < p->unkE9) {
            return 0;
        }
        p->unk47 = 0;
        p->unk48 = 0;
        break;
    case 4:
        a = &p->unk8[p->unk47];
        if (p->unk48 == 0) {
            a->n = p->unk48 = p->unk3C[4];
            n = 3;
            src = p->unk3C + 5;
            if (p->unk47 == 0) {
                D_8011CB00_dst[0] = a->data = (u8 *)p->unk8 + p->unkEA * 8;
            } else {
                D_8011CB00_dst[0] = a->data = a[-1].data + ((a[-1].n + 3) & ~3);
            }
        } else {
            n = 6;
            src = p->unk3C + 2;
        }
        n--;
        while (n != -1) {
            if (p->unk48 == 0) {
                break;
            }
            d = D_8011CB00_dst[0];
            *d = *src++;
            D_8011CB00_dst[0] = d + 1;
            p->unk48--;
            n--;
        }
        if (p->unk48 != 0) {
        ret0:
            return 0;
        }
        if (++p->unk47 >= p->unkEA) {
            p->unk49 = 6;
            p->unk46 = 0xFE;
            return 0;
        }
        p->unk48 = 0;
        goto ret0;
    }
    return 1;
}
