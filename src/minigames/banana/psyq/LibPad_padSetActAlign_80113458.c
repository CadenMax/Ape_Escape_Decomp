#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} Slot;

typedef struct Pad {
    u8 pad0[4];
    Slot *unk4;
    u8 pad8[0x14 - 0x8];
    void *unk14;
    void *unk18;
    u8 pad1C[0x20 - 0x1C];
    u8 *unk20;
    u8 pad24[0x2C - 0x24];
    u8 *unk2C;
    u8 pad30[0x35 - 0x30];
    u8 unk35;
    u8 unk36;
    u8 pad37[0x46 - 0x37];
    u8 unk46;
    u8 pad47[0x5D - 0x47];
    u8 unk5D[6];
    u8 pad63[0xE9 - 0x63];
    u8 unkE9;
} Pad;

extern s32 (*D_80118C1C_padFuncChkEng)(Pad *);

static void LibPad_sendAtActAlign_801134C0(Pad *p);
static s32 LibPad_recvAtActAlign_801134DC(Pad *p);

// Psy-Q LIBPAD _padSetActAlign, op-for-op twin of mini1/mini2.
s32 LibPad_padSetActAlign_80113458(Pad *p, u8 *data) {
    if (D_80118C1C_padFuncChkEng(p) != 0) {
        return 0;
    }
    p->unk46 = 1;
    p->unk14 = LibPad_sendAtActAlign_801134C0;
    p->unk20 = data;
    p->unk18 = LibPad_recvAtActAlign_801134DC;
    return 1;
}

static void LibPad_sendAtActAlign_801134C0(Pad *p) {
    p->unk36 = 0x4D;
    p->unk35 = 6;
    p->unk2C = p->unk20;
}

static s32 LibPad_recvAtActAlign_801134DC(Pad *p) {
    s32 i, j, n, lim;
    u8 *s;

    i = 0;
    if (p->unkE9 != 0) {
    do {
        s = p->unk20;
        n = 0;
        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                n++;
            }
        }
        lim = p->unk4[i].unk2;
        s = p->unk20;
        if (lim == 0) {
            lim = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                if (n < lim) {
                    p->unk5D[j] = 0xFF;
                    n--;
                } else {
                    p->unk5D[j] = i;
                }
            }
        }
    } while (++i < p->unkE9);
    }
    p->unk46 = 0xFE;
    return 0;
}
