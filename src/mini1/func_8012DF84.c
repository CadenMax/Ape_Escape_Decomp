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
    u8 unk21;
    u8 pad22;
    u8 unk23;
    u8 pad24[0xE5 - 0x24];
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
    u8 pad5[7];
    u8 unkC;
    u8 padD[3];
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

extern void func_8012FAB0(u8);
extern s32 func_8012FD08(u8, u8, u8);
extern u8 func_8012F2A0(void);
extern u8 func_8012FF58(u8, u8);
extern u16 func_8012FE88(u8, u32, u8);
extern s16 func_8012FD68(s32, s32, s32, s32, s32);
extern s16 func_80132920(s16, s16);
extern void func_8012FC08(u8, u8);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_8017EBB4[ch];
    o->unk4 = val;
}

void func_8012DF84(u8 arg0) {
    Chan *c;
    Ctrl *g;
    Voice *v;
    Out *o;
    s16 i;
    s16 id;
    s16 l;
    s16 r;
    s32 t;
    s32 k;
    u8 m;
    Rec *p;
    u8 *q;

    c = D_8017EBB8;
    c += arg0;
    g = &D_801806C0;
    if (c->unk3 == 0) {
        func_8012FAB0(arg0);
        return;
    }
    if (D_8018070C[3] != 0) {
        m = D_80180700[0];
        if (m == 0xFF) {
            c->unk21 = c->unk23 = c->unk2 - D_80180700[6];
        } else {
            if (m & 0x80) {
                c->unk23 = m + 0x80;
                g->unkC = 0;
            } else {
                c->unk23 = m;
                g->unkC = 1;
            }
            c->unk21 = 0;
        }
        for (i = c->unk21; i < c->unk23 + 1; i++) {
            if ((u8)func_8012FD08(D_80180700[0], i, c->unk2) == 0) {
                continue;
            }
            id = func_8012F2A0();
            if (id == 0xFF) {
                break;
            }
            D_80180704 += i;
            if (D_80180704->unkF & 1) {
                D_8017DB30[id].unk8 = 0;
                D_8017DB30[id].unkC = 1;
            } else {
                D_8017DB30[id].unk8 = 1;
                D_8017DB30[id].unkC = 0;
            }
            v = &D_8017DB30[id];
            v->unk0 = 1;
            v->unk2 = c->unk2;
            v->unk4 = c->unk0 & 0xF;
            v->unk6 = arg0;
            v->unkA = g->unk0;
            v->unkE = i;
            v->unk12 = 0;
            v->unk1A = 0;
            v->unk1C = 0;
            v->unk1E = 0;
            v->unk20 = 0;
            v->unk22 = c->unk20;
            v->unk28 = D_8018070C[0xE];
            v->unk2A = D_80180700[1];
            v->unk2C = D_8017EBA0[c->unk3 + 2];
            v->unk2E = D_80180704->unkB;
            v->unk30 = D_8013FF00[func_8012FF58(0, 0) >> 2][0];
            v->unk32 = D_8013FF00[func_8012FF58(0, 0) >> 2][1];
            q = D_8018070C;
            p = D_80180704;
            v->unk34 = q[3];
            v->unk36 = p->unk3;
            v->unk38 = q[0xA];
            v->unk3A = p->unkD;
            v->unk3C = q[0xC];
            v->unk3E = c->unk5;
            v->unk40 = p->unk2;
            v->unk42 = 0;
            v->unk44 = 0;
            v->unk4A = p->unkA;
            v->unk4C = q[4];
            v->unk4E = 0x78;
            if (q[0xB] == 0x7F) {
                v->unk18 = 1;
            }
            if ((D_80180704->unkF & 0x20) && D_8018070C[9]) {
                if (D_80180704->unkF & 0x40) {
                    v->unk10 = D_80180700[5];
                } else {
                    v->unk10 = D_80180704->unkE;
                }
                D_8017DB30[id].unk14 = 1;
                D_8017DB30[id].unk16 = D_8018070C[9];
            } else {
                D_8017DB30[id].unk14 = 0;
                D_8017DB30[id].unk16 = 0;
            }
            if (D_80180704->unkF & 0x10) {
                t = D_80180700[4];
            } else {
                t = D_80180704->unkD;
            }
            setvol(func_8012FD68(D_80180704->unk2, c->unk2, (s8)D_80180704->unk3, D_8018070C[0xA], t), id);
            l = func_8012FE88(arg0, func_8012FF58(0, 0), 0);
            r = func_8012FE88(arg0, func_8012FF58(0, 0), 1);
            if (g->unk32) {
                l = r = func_80132920(l, r);
            }
            k = id;
            o = &D_8017EBB4[k];
            o->unk0 = l;
            o->unk2 = r;
            o->unk6 = D_80180704->unk4 + D_8017E4C0[c->unk20].unk8;
            o->unk8 = D_80180704->unk6;
            o->unkA = D_80180704->unk8;
            func_8012FC08(arg0, id);
            if (D_80180704->unkF & 0x80) {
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
            if (id < 0x10) {
                g->unk14 &= ~(1 << id);
            } else {
                g->unk16 &= ~(1 << (id - 0x10));
            }
            g->unk0 += g->unk0 < 0x18;
            D_80180704 -= i;
            if (g->unkC) {
                g->unkC = 0;
                break;
            }
        }
    }
    c->unkC += 3;
}
