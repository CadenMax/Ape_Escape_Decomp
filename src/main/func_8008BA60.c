#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Node;

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12 - 6];
    u16 unk12;
    u8 pad14[4];
    u16 unk18;
    u8 pad1A[2];
    s16 unk1C;
    u8 pad1E[0x32 - 0x1E];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Thing;

typedef struct {
    u8 pad[0x8214];
    Thing *unk8214;
} Unk800EC410;

typedef struct {
    u8 pad0[0x58];
    s16 unk58;
    u8 pad5A[0x70 - 0x5A];
    s32 unk70;
} Unk800EC2A0;

extern Unk800EC410 D_800EC410;
extern Unk800EC2A0 D_800EC2A0_player;
extern s32 func_80046638(s32, s32, s32);
extern void func_8008BE94(Thing *);

s32 func_8008BA60(Thing *a, Node *n, s32 dist, s16 id) {
    s16 type;
    s16 kind;
    s32 lo;
    u16 st;
    Thing *t;
    s16 c;
    s16 m;
    s32 h;
    s16 v;

    type = a->unk12 & 0xFF;
    kind = a->unk12 & 0xF00;
    switch (n->unk2) {
    case 'A':
        break;
    case 'M':
        if (D_800EC2A0_player.unk58 == id) {
            u16 st = a->unk18;
            if ((st & 0xF) == 1 && (D_800EC2A0_player.unk70 & 0xF0) != 0x60) {
                a->unk18 = (st & 0x8000) | 2;
                if (type == 0) {
                    a->unk1C = 0x20;
                    a->unk32 = n->unk4;
                    a->unk34 = st & 0xF;
                }
                break;
            }
            else if ((a->unk18 & 0xF) == 2 && a->unk34 == 0 && type == 0) {
                a->unk18 = (a->unk18 & 0x8000) | 1;
                a->unk1C = 0;
                a->unk34 = 0;
            }
            break;
        }
        lo = a->unk18 & 0xF;
        goto common;
    case 'T':
        if (n->unk4 >= 0) {
            dist = func_80046638(D_800EC410.unk8214[n->unk4].unk0 - a->unk0, D_800EC410.unk8214[n->unk4].unk2 - a->unk2, D_800EC410.unk8214[n->unk4].unk4 - a->unk4);
        }
        if (dist < n->unk6) {
            u16 st = a->unk18;
            lo = st & 0xF;
            if (lo != 1) {
                break;
            }
            a->unk18 = (st & 0x8000) | 2;
            if (type == 0) {
                a->unk1C = 0x20;
                a->unk32 = 0;
                a->unk34 = lo;
            }
            a->unk18 |= 0x100;
            break;
        }
        lo = a->unk18 & 0x10F;
    common:
        if (lo == 2 && (type == 2 || type == 8 || type == 0xC) && a->unk32 == 0) {
            a->unk18 = (a->unk18 & 0x8000) | 1;
        }
        break;
    case 'C':
        if (n->unk4 < dist) {
            func_8008BE94(a);
        }
        break;
    case 'S':
        st = a->unk18;
        if ((st & 0xF) != 1) {
            break;
        }
        if ((D_800EC410.unk8214[n->unk4].unk18 & 0xF) != 2) {
            break;
        }
        a->unk18 = (st & 0x8000) | 2;
        if (type != 0) {
            break;
        }
        a->unk1C = 0x20;
        a->unk32 = n->unk6;
        a->unk34 = st & 0xF;
        break;
    case 'Z':
        if ((a->unk18 & 0xF) != 2) {
            break;
        }
        if (n->unk6 == 0 || (a->unk12 & 0xF00) == 0x600) {
            v = n->unk4;
            goto store;
        }
        c = ++a->unk32;
        if (a->unk34 == 0) {
            if (c > n->unkA) {
                a->unk32 = 0;
                a->unk34 = 1;
            }
        zero:
            a->unk1C = 0;
            break;
        } else {
            if (c > (m = n->unk8)) {
                a->unk32 = 0;
                a->unk34 = 0;
                goto zero;
            } else {
                if (kind == 0x300) {
                    h = m / 2;
                    if (c < h) {
                        a->unk1C = n->unk4 * c / h;
                        break;
                    }
                    v = n->unk4 - n->unk4 * (c - h) / h;
                } else {
                    v = n->unk4;
                }
            store:
                a->unk1C = v;
                break;
            }
        }
        break;
    }
    return 0;
}
