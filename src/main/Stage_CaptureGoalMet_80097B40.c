#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[2];
    u16 unk812C;
    u8 pad812E[0x8136 - 0x812E];
    u16 unk8136;
    u8 pad8138[0x816E - 0x8138];
    s16 unk816E;
    u8 pad8170[0x818E - 0x8170];
    s16 unk818E;
    s16 unk8190;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern s32 Save_ProgressByte_8009648C(s32);

// True once enough monkeys are caught: +0x816E (caught) against +0x8190 (the
// HUD's monkey count) in Time Attack, or against +0x8190 / +0x818E depending on
// +0x8136 elsewhere; levels 0x11, 0x16 and 0x18..0x1D also need a story flag
// (Save_ProgressByte_8009648C(n) == 5).
s32 Stage_CaptureGoalMet_80097B40(void) {
    UnkEC410 *g = &D_800EC410;
    UnkEC410 *h;
    u16 n;

    if (g->unk8128 == 0x13) {
        return g->unk816E >= g->unk8190;
    }
    switch (g->unk812C) {
    case 0x16:
        if (Save_ProgressByte_8009648C(0) != 5) {
            return 0;
        }
        if (g->unk816E >= g->unk8190) {
            goto yes;
        }
        return 0;
    case 0x11:
        if (Save_ProgressByte_8009648C(1) != 5) {
            return 0;
        }
        if (g->unk816E >= g->unk8190) {
            goto yes;
        }
        return 0;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        if (Save_ProgressByte_8009648C(3) != 5) {
            return 0;
        }
        if (D_800EC410.unk816E >= D_800EC410.unk8190) {
        yes:
            return 1;
        }
        return 0;
    }
    h = &D_800EC410;
    n = h->unk8136;
    if (n == 0 && h->unk816E >= h->unk8190) {
        goto yes;
    }
    if (n == 1 && h->unk816E >= h->unk818E) {
        goto yes;
    }
    if (n == 2 && h->unk816E >= h->unk818E) {
        goto yes;
    }
    return 0;
}
