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

extern Chan D_8017EBB8[];
extern Voice D_8017DB30[];
extern Ctrl D_801806C0;
extern Out *D_8017EBB4;
extern u8 *D_80180700;
extern Rec *D_80180704;
extern u8 *D_8018070C;
extern u8 *D_8017EBA0;
extern u8 D_8013FF00[][2];
extern Tbl D_8017E4C0[];

extern u8 func_8012F8F8(u8);
extern s32 func_8012F484(u8, u8);
extern u8 func_8012FF58(u8, u8);
extern u16 func_8012FE88(u8, u32, u8);
extern s16 func_8012FD68(s32, s32, s32, s32, s32);
extern s16 func_801329A8(u16, s32);
extern s16 func_80132920(s16, s16);
extern void func_8012FC08(u8, u8);
extern void func_8012FC64(s32, u32);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_8017EBB4[ch];
    o->unk4 = val;
}

void func_8012D804(u8 arg0) {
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

    c = D_8017EBB8;
    c += arg0;
    g = &D_801806C0;
    if (c->unk3 == 0) {
        func_8012F8F8(arg0);
        return;
    }
    n = c->unk2 - D_80180700[6];
    d = n;
    if (d < 0) {
        return;
    }
    D_80180704 += d;
    D_8018070C[0xA] = 0x40;
    id = (u8)func_8012F484(D_80180704->unk0, D_80180704->unk1);
    if (id == 0xFF) {
        c->unkC += 4;
        g->unk4 = 0;
        return;
    }
    if (D_80180704->unkF & 1) {
        D_8017DB30[id].unk8 = 0;
        D_8017DB30[id].unkC = 1;
    } else {
        D_8017DB30[id].unk8 = 1;
        D_8017DB30[id].unkC = 0;
    }
    {
        Voice *vb = D_8017DB30;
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
    v->unk1E = D_80180704->unk1;
    v->unk20 = D_80180704->unk0;
    v->unk22 = c->unk20;
    v->unk24 = c->unk1D;
    v->unk26 = c->unk1F;
    v->unk28 = D_8018070C[0xE];
    v->unk2A = D_80180700[1];
    v->unk2C = D_8017EBA0[c->unk3 + 2];
    v->unk2E = D_80180704->unkB;
    v->unk30 = D_8013FF00[func_8012FF58(4, 0) >> 2][0];
    v->unk32 = D_8013FF00[func_8012FF58(4, 0) >> 2][1];
    q = D_8018070C;
    p = D_80180704;
    v->unk34 = q[3];
    v->unk36 = p->unk3;
    v->unk38 = q[0xA];
    v->unk3A = p->unkD;
    v->unk3C = q[0xC];
    v->unk3E = c->unk5;
    v->unk40 = p->unk2;
    v->unk44 = 0;
    v->unk4A = D_80180704->unkA;
    v->unk4C = D_80180704->unkC;
    v->unk4E = 0x78;
    v->unk62 = 0;
    g->unk0 += g->unk0 < 0x18;
    if (D_80180704->unkF & 0x20) {
        if (D_80180704->unkF & 0x40) {
            v->unk10 = D_80180700[5];
        } else {
            v->unk10 = D_80180704->unkE;
        }
        D_8017DB30[id].unk14 = 1;
        D_8017DB30[id].unk16 = 0x7F;
    } else {
        v->unk14 = 0;
    }
    a = func_8012FE88(arg0, func_8012FF58(4, 0), 0);
    b = func_8012FE88(arg0, func_8012FF58(4, 0), 1);
    if (D_80180704->unkF & 0x10) {
        t = D_80180700[4];
    } else {
        t = D_80180704->unkD;
    }
    if (c->unkE5) {
        s16 ch = id;
        s32 m = (u16)func_8012FD68(D_80180704->unk2, c->unk2, (s8)D_80180704->unk3, D_8018070C[0xA], t) * c->unkE8;
        Out *o2 = &D_8017EBB4[ch];

        o2->unk4 = m >> 12;
        l = func_801329A8(a, c->unkEA);
        r = func_801329A8(b, c->unkEC);
        D_8017DB30[id].unk42 = 1;
    } else {
        setvol(func_8012FD68(D_80180704->unk2, c->unk2, (s8)D_80180704->unk3, D_8018070C[0xA], t), id);
        l = func_801329A8(a, 0x1000);
        r = func_801329A8(b, 0x1000);
        D_8017DB30[id].unk42 = 0;
    }
    if (g->unk32) {
        l = r = func_80132920(l, r);
    }
    o = &D_8017EBB4[id];
    k = id;
    o->unk0 = l;
    o->unk2 = r;
    o->unk6 = D_80180704->unk4 + D_8017E4C0[c->unk20].unk8;
    o->unk8 = D_80180704->unk6;
    o->unkA = D_80180704->unk8;
    func_8012FC08(arg0, id);
    if (c->unkE6) {
        if (k < 0x10) {
            g->unk10 |= 1 << k;
        } else {
            g->unk12 |= 1 << (k - 0x10);
        }
    } else if (D_80180704->unkF & 0x80) {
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
    if (D_80180704->unkF & 2) {
        func_8012FC64(arg0, id);
        ((u16 *)D_8017EBB4)[0x1AA / 2] = (((u16 *)D_8017EBB4)[0x1AA / 2] & 0xC0FF) | (D_80180704->unk2 << 8);
    } else {
        if (id < 0x10) {
            g->unk14 &= ~(1 << id);
        } else {
            g->unk16 &= ~(1 << (id - 0x10));
        }
    }
    D_80180704 -= n;
    c->unkC += 4;
}
