#include "ctx.h"

typedef struct Unk56 {
    s16 unk0;
    s16 unk2;
    u8  pad4[0x8];
    s16 unkC;
    s16 unkE;
    u8  pad10[0x16];
    s16 unk26;
    u8  pad28[0x10];
} Unk56;

typedef struct Unk24 {
    u8  pad0[0x8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8  padE[0x8];
    s16 unk16;
} Unk24;

typedef struct Unk32 {
    u8  pad0[0x12];
    s16 unk12;
    u8  pad14[0xC];
} Unk32;

typedef struct GlobalTable {
    u8 pad0[0x8214];
    Unk56 *unk8214;
    u8 pad8218[0x10];
    Unk24 *unk8228;
} GlobalTable;

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctrl;

extern GlobalTable D_800EC410;
extern Unk32 *D_800B4E24;
extern s16 D_80141B3C;

extern s16 func_800879B8(s32, s32);
extern void func_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_801400C4(Ctrl *p) {
    Unk56 *sp;
    Unk24 *ep;
    s32 val;
    s32 idx;
    u16 t;

    val = 0;
    sp = &D_800EC410.unk8214[p->unk4];
    if (p->unk8 >= 0) {
        ep = &D_800EC410.unk8228[p->unk8];
        val = ep->unk16;
    }

    switch (p->unk2) {
    case 0:
        t = p->unk12;
        if (val < p->unk12) {
            p->unk2 = 2;
            p->unk12 = t - p->unkE;
        } else {
            p->unk12 = val;
            if (val < p->unkA) {
                break;
            }
            p->unk12 = p->unkA;
            p->unk2 = 1;
            p->unk6 = p->unkC;
        }
        break;
    case 1:
        p->unk6--;
        if (p->unk6 < 0) {
            p->unk2 = 2;
        }
        break;
    case 2:
        p->unk12 -= p->unkE;
        if (p->unk12 < val) {
            p->unk12 = val;
            if (val < p->unkA) {
                p->unk2 = 0;
                break;
            }
            p->unk12 = p->unkA;
            p->unk2 = 1;
            p->unk6 = p->unkC;
        } else if (p->unk12 < 0) {
            p->unk12 = 0;
            p->unk2 = 0;
        }
        break;
    }

    if (p->unk12 > 0) {
        if (D_80141B3C < 0) {
            D_80141B3C = func_800879B8(1, 0x7F);
        } else {
            func_80087C0C(0x7F, D_80141B3C, 0x2000, sp);
        }
    } else if (D_80141B3C >= 0) {
        Sound_StopSE_80088144(0x7F, D_80141B3C);
        D_80141B3C = -1;
    }

    sp->unk2 = p->unk14 + p->unk10 * p->unk12;
    idx = sp->unkE;
    sp->unk26 = p->unk14 + p->unk10 * p->unk12;
    sp->unkC = 0;
    if (idx >= 0) {
        D_800B4E24[idx].unk12 = p->unk14 + p->unk10 * p->unk12;
    }
    if (p->unk16 >= 0) {
        ep = &D_800EC410.unk8228[p->unk16];
        idx = ep->unkC;
        if (idx >= 0) {
            D_800B4E24[idx].unk12 = ep->unk8 + p->unk10 * p->unk12;
        }
    }
    return 0;
}
