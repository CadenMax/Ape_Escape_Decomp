#include "ctx.h"

typedef struct Chan {
    u8 pad0[0xE8];
    u16 unkE8;
    u16 unkEA;
    u16 unkEC;
    u8 padEE[0x12];
    u8 unk100;
    u8 unk101;
    u8 pad102[0x16];
    u8 unk118;
    u8 pad119[7];
} Chan;

typedef struct Voice {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 pad8[4];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 pad18;
    u16 unk1A;
    u16 unk1C;
    u16 pad1E[7];
    u16 unk2C;
    u16 pad2E;
    u16 unk30;
    u16 unk32;
    u16 pad34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u16 pad3E;
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u16 pad4A;
    u16 unk4C;
    u16 unk4E;
    u16 unk50;
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u16 unk58;
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
} Voice;

typedef struct Out {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
} Out;

typedef struct Ctrl {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0xA];
    u16 unk3E;
} Ctrl;

extern Chan D_800F5B80[];
extern Voice D_800E08B0[];
extern Ctrl D_800F7680;
extern Out *D_800E1934;
extern u16 *D_800E1924;
extern u8 *D_800E1928;
extern u8 D_800B4250[][2];

extern s16 func_8009E674(s32, s32, s32, s32, s32);
extern s16 func_800A0B44(u16, u16);
extern s16 func_800A12DC(u16, s32);
extern s16 func_800A1254(s16, s16);
extern u8 func_800A0BEC(u8, u8, u8, u8);

void func_8009CEF8(void) {
    Chan *p;
    Ctrl *c;
    Out *tp;
    Out *tq;
    s16 res;
    s16 i;
    u8 note;
    s8 fine;
    u8 pan;
    u8 vol;
    u8 flag;
    u8 t;
    s32 v;
    s32 q;
    s32 w;
    s32 fa;
    s32 fb;
    s32 d;
    s32 n;
    s16 scale;
    s16 l;
    s16 r;

    p = D_800F5B80;
    c = &D_800F7680;
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0[i].unk0 != 1) {
            continue;
        }
        p += D_800E08B0[i].unk6;
        if (D_800E08B0[i].unk14 == 1 || D_800E08B0[i].unk44 == 1 || p->unk100 == 1) {
            fine = D_800E08B0[i].unk36;
            note = D_800E08B0[i].unk2;
            pan = D_800E08B0[i].unk40;
            vol = D_800E08B0[i].unk38;
            flag = D_800E08B0[i].unk3A;
            if (D_800E08B0[i].unk14 == 1 || D_800E08B0[i].unk44 == 1) {
                if (pan <= note) {
                    pan = 0x78 - (note - pan);
                } else {
                    pan = pan - note + 0x78;
                }
                if (D_800E08B0[i].unk14 != 0) {
                    if (c->unk3E == 0x3C && (D_800E08B0[i].unk3C & 0xFFF) == 0x78) {
                        if (D_800E08B0[i].unk3C & 0xF000) {
                            D_800E08B0[i].unk3C = (D_800E08B0[i].unk3C & 0xFFF) | ((D_800E08B0[i].unk3C & 0xF000) - 0x1000);
                            D_800E08B0[i].unk12 += D_800E08B0[i].unk3C & 0xFFF;
                        } else {
                            D_800E08B0[i].unk3C |= 0x6000;
                        }
                    } else {
                        D_800E08B0[i].unk12 += D_800E08B0[i].unk3C & 0xFFF;
                    }
                    if (D_800E08B0[i].unk12 >= 0xF0) {
                        D_800E08B0[i].unk12 = (D_800E08B0[i].unk3C & 0xFFF) >> 1;
                    }
                    note = D_800E08B0[i].unk4E;
                    t = D_800E1928[D_800E1924[D_800E08B0[i].unk10 + 1] + (D_800E08B0[i].unk12 >> 2)];
                    if (D_800E08B0[i].unk1C == 0) {
                        if (D_800E08B0[i].unk38 >= 0x40) {
                            q = (D_800E08B0[i].unk38 - 0x40) * D_800E08B0[i].unk3A / 64; note += q; fa = (D_800E08B0[i].unk38 - 0x40) * D_800E08B0[i].unk3A / 4; fb = q << 4;
                        } else {
w = (0x40 - D_800E08B0[i].unk38) * D_800E08B0[i].unk3A / 64; note -= w; fb = (0x40 - D_800E08B0[i].unk38) * D_800E08B0[i].unk3A / 4; fa = w << 4;
                        }
fine += fa - fb;
                        flag = 1;
                    }
                    vol = (t * D_800E08B0[i].unk16) / 255 - (((D_800E08B0[i].unk16 + 1) >> 1) - 0x40);
                }
                if (D_800E08B0[i].unk44 != 0 && D_800E08B0[i].unk62 != 0) {
                    D_800E08B0[i].unk62--;
                    if (D_800E08B0[i].unk60 & 0x80) {
note = D_800E08B0[i].unk4E - ((D_800E08B0[i].unk64 - D_800E08B0[i].unk62) * (0x100 - D_800E08B0[i].unk60) / 10) / D_800E08B0[i].unk64; fine -= ((D_800E08B0[i].unk64 - D_800E08B0[i].unk62) * (u8)-(u8)D_800E08B0[i].unk60 * 192) / (D_800E08B0[i].unk64 * 120) % 16;
                    } else {
note = D_800E08B0[i].unk4E + ((D_800E08B0[i].unk64 - D_800E08B0[i].unk62) * D_800E08B0[i].unk60 / 10) / D_800E08B0[i].unk64; fine += ((D_800E08B0[i].unk64 - D_800E08B0[i].unk62) * D_800E08B0[i].unk60 * 192) / (D_800E08B0[i].unk64 * 120) % 16;
                    }
                    if (note < 0xD) {
                        note = 0xC;
                    }
                    if (note > 0xF2) {
                        note = 0xF3;
                    }
                    p->unk118 = note;
                    if (D_800E08B0[i].unk62 == 0) {
                        D_800E08B0[i].unk4E = note;
                        D_800E08B0[i].unk44 = 0;
                    }
                }
            }
            if (D_800E08B0[i].unk42 == 1 || p->unk100 == 1) {
                scale = p->unkE8;
            } else {
                scale = 0x1000;
            }
            res = ((u16)func_8009E674(pan, note, fine, vol, flag) * scale) >> 12;
            tp = D_800E1934 + i;
            tp->unk4 = res;
        }
        if (D_800E08B0[i].unk1A == 1) {
            if (D_800E08B0[i].unk46 == 1 || D_800E08B0[i].unk48 == 1 || p->unk101 == 1) {
                if (D_800E08B0[i].unk46 != 0) {
                    if (D_800E08B0[i].unk50 == D_800E08B0[i].unk52) {
                        D_800E08B0[i].unk46 = 0;
                    } else if (D_800E08B0[i].unk54 != 0) {
                        D_800E08B0[i].unk2C = func_800A0BEC(D_800E08B0[i].unk50, D_800E08B0[i].unk52, D_800E08B0[i].unk56, D_800E08B0[i].unk54);
                        D_800E08B0[i].unk54--;
                    } else {
                        D_800E08B0[i].unk2C = D_800E08B0[i].unk50;
                        D_800E08B0[i].unk46 = 0;
                    }
                }
                if (D_800E08B0[i].unk48 != 0) {
                    if (D_800E08B0[i].unk58 == D_800E08B0[i].unk5A) {
                        D_800E08B0[i].unk48 = 0;
                    } else {
                        if (D_800E08B0[i].unk5C != 0) {
                            D_800E08B0[i].unk4C = func_800A0BEC(D_800E08B0[i].unk58, D_800E08B0[i].unk5A, D_800E08B0[i].unk5E, D_800E08B0[i].unk5C);
                            D_800E08B0[i].unk5C--;
                        } else {
                            D_800E08B0[i].unk4C = D_800E08B0[i].unk58;
                            D_800E08B0[i].unk48 = 0;
                        }
                        D_800E08B0[i].unk30 = D_800B4250[D_800E08B0[i].unk4C >> 2][0];
                        D_800E08B0[i].unk32 = D_800B4250[D_800E08B0[i].unk4C >> 2][1];
                    }
                }
                l = func_800A0B44(i, 0);
                r = func_800A0B44(i, 1);
                if (D_800E08B0[i].unk42 == 1 || p->unk101 == 1) {
                    l = func_800A12DC(l, p->unkEA);
                    r = func_800A12DC(r, p->unkEC);
                }
                if (c->unk32 != 0) {
                    l = r = func_800A1254(l, r);
                }
                tq = D_800E1934 + i;
                tq->unk0 = l;
                tq->unk2 = r;
            }
        }
        p -= D_800E08B0[i].unk6;
    }
}
