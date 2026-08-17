#include "ctx.h"

typedef struct Unk5B80 {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x17];
    u8 unk27;
    u8 pad28[0xDC];
    u16 unk104;
    u16 unk106;
    u8 unk108;
    u8 pad109[3];
    s32 unk10C;
    u32 unk110;
    u32 unk114;
    u8 pad118[8];
} Unk5B80;

typedef struct Unk7680 {
    u8 pad0[0x3E];
    u16 unk3E;
} Unk7680;

extern Unk5B80 D_800F5B80[];
extern Unk7680 D_800F7680;
extern u8 *D_800E1914;

void func_800A029C(u8 arg0) {
    Unk5B80 *p;
    Unk7680 *cfg;
    u8 *data;
    u16 i;
    u32 c;
    s32 period;
    s32 base;
    s32 v;
    s32 r;

    i = 0;
    p = D_800F5B80;
    cfg = &D_800F7680;
    p += arg0;
    data = D_800E1914;
    do {
        c = data[p->unkC];
        p->unkC++;
        p->unk114 <<= 7;
        if (c & 0x80) {
            p->unk114 |= c & 0x7F;
        } else {
            p->unk114 = c | p->unk114;
            break;
        }
        i++;
    } while (i < 4);

    if (p->unk27 != 0) {
        p->unk104 = 60;
        p->unk106 = 480;
    }
    if (p->unk104 == 0) {
        return;
    }
    base = p->unk114 * 10;
    p->unk110 = base;
    period = (p->unk104 * p->unk106 * 10) / (cfg->unk3E * 60);
    if (p->unk108 != 0) {
        p->unk108 = 0;
        v = base - (period - p->unk10C);
    } else {
        v = base + p->unk10C;
    }
    r = v % period;
    if (period < r * 2) {
        p->unk110 = v + (period - r);
        p->unk108 = 1;
    } else {
        p->unk110 = v - r;
    }
    p->unk10C = v % period;
    p->unk114 = p->unk110 / period;
}
