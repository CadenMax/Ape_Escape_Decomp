#include "ctx.h"

typedef struct Chan {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4;
    u8 unk5;
    u8 pad6[6];
    s32 unkC;
    u8 pad10[0xD];
    u8 unk1D;
    u8 pad1E;
    u8 unk1F;
    u8 unk20;
    u8 pad21[0xE5 - 0x21];
    u8 unkE5;
    u8 unkE6;
    u8 padE7;
    u16 unkE8;
    u16 unkEA;
    u16 unkEC;
    u8 padEE[0x120 - 0xEE];
} Chan;

typedef struct Voice {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u16 unk3E;
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u16 unk4A;
    u16 unk4C;
    u16 unk4E;
    u16 pad50[9];
    u16 unk62;
    u16 unk64;
} Voice;

typedef struct Out {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[4];
} Out;

typedef struct Ctrl {
    u8 unk0;
    u8 pad1[3];
    u8 unk4;
    u8 pad5[0xB];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[0x32 - 0x18];
    u16 unk32;
} Ctrl;

typedef struct Rec {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Rec;

typedef struct Tbl {
    u8 pad0[8];
    u16 unk8;
    u8 padA[2];
} Tbl;

extern Chan D_800F5B80[];
extern Voice D_800E08B0[];
extern Ctrl D_800F7680;
extern Out *D_800E1934;
extern u8 *D_800B4EA8;
extern Rec *D_800B4EB0;
extern u8 *D_800B4EA0;
extern u8 *D_800E1920;
extern u8 D_800B4250[][2];
extern Tbl D_800E1240[];

extern u8 func_8009E204(u8);
extern s32 func_8009DD80(u8, u8);
extern u8 func_8009E864(u8, u8);
extern u16 func_8009E794(u8, u32, u8);
extern s16 func_8009E674(s32, s32, s32, s32, s32);
extern s16 func_800A12DC(u16, s32);
extern s16 func_800A1254(s16, s16);
extern void func_8009E514(u8, u8);
extern void func_8009E570(s32, u32);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_800E1934[ch];
    o->unk4 = val;
}

void func_8009C0DC(u8 arg0) {
    Chan *c;
    Ctrl *g;
    Voice *v;
    Out *o;
    s32 d;
    s16 n;
    s16 id;
    s16 l;
    s16 r;
    u16 a;
    u16 b;
    s32 t;
    s32 k;
    Rec *p;
    u8 *q;

    c = D_800F5B80;
    c += arg0;
    g = &D_800F7680;
    if (c->unk3 == 0) {
        func_8009E204(arg0);
        return;
    }
    n = c->unk2 - D_800B4EA8[6];
    d = n;
    if (d < 0) {
        return;
    }
    D_800B4EB0 += d;
    D_800B4EA0[0xA] = 0x40;
    id = (u8)func_8009DD80(D_800B4EB0->unk0, D_800B4EB0->unk1);
    if (id == 0xFF) {
        c->unkC += 4;
        g->unk4 = 0;
        return;
    }
    if (D_800B4EB0->unkF & 1) {
        D_800E08B0[id].unk8 = 0;
        D_800E08B0[id].unkC = 1;
    } else {
        D_800E08B0[id].unk8 = 1;
        D_800E08B0[id].unkC = 0;
    }
    {
        Voice *vb = D_800E08B0;
        v = &vb[id];
    }
    v->unk0 = 1;
    v->unk2 = c->unk2;
    v->unk4 = c->unk0 & 0xF;
    v->unk6 = arg0;
    v->unkA = g->unk0;
    v->unkE = n;
    v->unk12 = 0;
    v->unk18 = 0;
    v->unk1A = 1;
    v->unk1C = 4;
    v->unk1E = D_800B4EB0->unk1;
    v->unk20 = D_800B4EB0->unk0;
    v->unk22 = c->unk20;
    v->unk24 = c->unk1D;
    v->unk26 = c->unk1F;
    v->unk28 = D_800B4EA0[0xE];
    v->unk2A = D_800B4EA8[1];
    v->unk2C = D_800E1920[c->unk3 + 2];
    v->unk2E = D_800B4EB0->unkB;
    v->unk30 = D_800B4250[func_8009E864(4, 0) >> 2][0];
    v->unk32 = D_800B4250[func_8009E864(4, 0) >> 2][1];
    q = D_800B4EA0;
    p = D_800B4EB0;
    v->unk34 = q[3];
    v->unk36 = p->unk3;
    v->unk38 = q[0xA];
    v->unk3A = p->unkD;
    v->unk3C = q[0xC];
    v->unk3E = c->unk5;
    v->unk40 = p->unk2;
    v->unk44 = 0;
    v->unk4A = D_800B4EB0->unkA;
    v->unk4C = D_800B4EB0->unkC;
    v->unk4E = 0x78;
    v->unk62 = 0;
    g->unk0 += g->unk0 < 0x18;
    if (D_800B4EB0->unkF & 0x20) {
        if (D_800B4EB0->unkF & 0x40) {
            v->unk10 = D_800B4EA8[5];
        } else {
            v->unk10 = D_800B4EB0->unkE;
        }
        D_800E08B0[id].unk14 = 1;
        D_800E08B0[id].unk16 = 0x7F;
    } else {
        v->unk14 = 0;
    }
    a = func_8009E794(arg0, func_8009E864(4, 0), 0);
    b = func_8009E794(arg0, func_8009E864(4, 0), 1);
    if (D_800B4EB0->unkF & 0x10) {
        t = D_800B4EA8[4];
    } else {
        t = D_800B4EB0->unkD;
    }
    if (c->unkE5) {
        s16 ch = id;
        s32 m = (u16)func_8009E674(D_800B4EB0->unk2, c->unk2, (s8)D_800B4EB0->unk3, D_800B4EA0[0xA], t) * c->unkE8;
        Out *o2 = &D_800E1934[ch];

        o2->unk4 = m >> 12;
        l = func_800A12DC(a, c->unkEA);
        r = func_800A12DC(b, c->unkEC);
        D_800E08B0[id].unk42 = 1;
    } else {
        setvol(func_8009E674(D_800B4EB0->unk2, c->unk2, (s8)D_800B4EB0->unk3, D_800B4EA0[0xA], t), id);
        l = func_800A12DC(a, 0x1000);
        r = func_800A12DC(b, 0x1000);
        D_800E08B0[id].unk42 = 0;
    }
    if (g->unk32) {
        l = r = func_800A1254(l, r);
    }
    o = &D_800E1934[id];
    k = id;
    o->unk0 = l;
    o->unk2 = r;
    o->unk6 = D_800B4EB0->unk4 + D_800E1240[c->unk20].unk8;
    o->unk8 = D_800B4EB0->unk6;
    o->unkA = D_800B4EB0->unk8;
    func_8009E514(arg0, id);
    if (c->unkE6) {
        if (k < 0x10) {
            g->unk10 |= 1 << k;
        } else {
            g->unk12 |= 1 << (k - 0x10);
        }
    } else if (D_800B4EB0->unkF & 0x80) {
        if (k < 0x10) {
            g->unk10 |= 1 << k;
        } else {
            g->unk12 |= 1 << (k - 0x10);
        }
    } else {
        if (k < 0x10) {
            g->unk10 &= ~(1 << k);
        } else {
            g->unk12 &= ~(1 << (k - 0x10));
        }
    }
    if (D_800B4EB0->unkF & 2) {
        func_8009E570(arg0, id);
        ((u16 *)D_800E1934)[0x1AA / 2] = (((u16 *)D_800E1934)[0x1AA / 2] & 0xC0FF) | (D_800B4EB0->unk2 << 8);
    } else {
        if (id < 0x10) {
            g->unk14 &= ~(1 << id);
        } else {
            g->unk16 &= ~(1 << (id - 0x10));
        }
    }
    D_800B4EB0 -= n;
    c->unkC += 4;
}
