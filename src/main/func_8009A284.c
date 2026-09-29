#include "ctx.h"

typedef struct Monkey {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
    u8 pad2E[0x7A - 0x2E];
    u8 unk7A;
    u8 pad7B[0x250 - 0x7B];
} Monkey;

typedef struct Cam {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    u16 unk60;
    u8 pad62[2];
    u16 unk64;
} Cam;

typedef struct Info {
    u8 pad0[4];
    s16 unk4;
    s16 pad6;
    s16 unk8;
    u8 padA[0x18 - 0xA];
    Monkey *unk18;
    s32 unk1C;
} Info;

typedef struct Obj {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[6];
    u16 unkC;
    u8 padE[0x20 - 0xE];
    s32 unk20;
    u8 pad24[4];
} Obj;

typedef struct Big {
    u8 pad0[0x8240];
    Obj *unk8240;
    u8 pad8244[0x8294 - 0x8244];
    s32 unk8294;
} Big;

extern Monkey D_800E55C0_monkeys[];
extern Cam D_800EC2A0_player;
extern Info D_800F51E0_gadgets;
extern Big D_800EC410;
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_800465A4(s32);
extern u8 *func_80097F68(s32, s32 *);

s32 func_8009A284(void) {
    SVECTOR v;
    s32 n;
    Monkey *m;
    Obj *o;
    Obj *list;
    u8 *p;
    s32 total;
    s32 cnt;
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 d;
    s32 dot;
    s32 w;

    total = 0;
    cnt = 0;
    best = 0;
    for (i = 0; i < 8; i++) {
        m = &D_800E55C0_monkeys[i];
        if ((u32)(m->unk7A - 2) < 2 || m->unk7A == 0) {
            continue;
        }
        v.vx = m->unk24 - D_800EC2A0_player.unk24 + ((s16)D_800EC2A0_player.unk60 >> 5);
        v.vy = 0;
        v.vz = m->unk2C - D_800EC2A0_player.unk2C + ((s16)D_800EC2A0_player.unk64 >> 5);
        d = func_800465A4(func_80030200(&v, &v));
        dot = (v.vx * D_800F51E0_gadgets.unk4 + v.vz * D_800F51E0_gadgets.unk8) >> 12;
        cnt++;
        if (dot < 0xDDC) {
            continue;
        }
        if (d > 0x200) {
            dot -= 0xDDB;
            dot = (dot << 12) / (d * 0x225 / 4 + 1) + 2;
        } else {
            dot = 0x1000 / (d / 4 + 1) + 2;
        }
        total += dot;
        if (best < dot) {
            best = dot;
            D_800F51E0_gadgets.unk1C = 1;
            D_800F51E0_gadgets.unk18 = m;
        }
    }
    if (cnt == 0) {
        list = D_800EC410.unk8240;
        for (i = 0; i < D_800EC410.unk8294; i++) {
            o = &list[i];
            p = func_80097F68(o->unk20, &n);
            if (p == 0) {
                break;
            }
            k = 0;
            for (j = 0; j < 8; j++) {
                if ((u32)(p[j] - 2) < 2) {
                    k++;
                }
            }
            if (k < n) {
                v.vx = o->unk4 - D_800EC2A0_player.unk24;
                v.vy = 0;
                v.vz = o->unkC - D_800EC2A0_player.unk2C;
                d = func_800465A4(func_80030200(&v, &v));
                dot = (v.vx * D_800F51E0_gadgets.unk4 + v.vz * D_800F51E0_gadgets.unk8) >> 12;
                if (dot >= 0xDDC) {
                    total = 1;
                }
            }
        }
    }
    if (total > 0x20) {
        total = 0x20;
    }
    return total;
}
