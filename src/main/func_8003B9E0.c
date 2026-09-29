#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    s16 unk60;
    s16 pad62;
    s16 unk64;
    s16 pad66;
    SVECTOR unk68;
    SVECTOR unk70;
    u8 unk78;
    u8 unk79;
    u8 pad7A[2];
    u8 unk7C;
    u8 pad7D[0x94 - 0x7D];
    s16 unk94;
    s16 unk96;
    u8 pad98[0x120 - 0x98];
    s16 unk120;
    u8 pad122[0x128 - 0x122];
    u16 unk128;
    u8 pad12A[0x20C - 0x12A];
    s32 unk20C;
    u8 pad210[0x220 - 0x210];
    s16 unk220;
    u8 pad222[0x230 - 0x222];
    s32 unk230;
    u8 pad234[0x24B - 0x234];
    u8 unk24B;
    u32 unk24C;
} Monkey;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    u8 pad6[0x88 - 6];
} Speed;

extern Monkey *D_800B4DC8_curMonkey;
extern Speed *D_800B4DB0;
extern s32 D_800AEC40;

extern s32 func_80033C54(void);
extern void *func_800A3820(void *, s32, s32);
extern void func_8006E13C(SVECTOR *, SVECTOR *, s32);
extern s32 func_80033A0C(void);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_80033C20(void);

void func_8003B9E0(void) {
    SVECTOR b;
    SVECTOR a;
    SVECTOR w;
    Monkey *m1, *m2, *m3, *m4, *m5;
    s32 spd;
    s32 d;
    s32 n1;
    s32 n2;
    s32 n3;
    s16 t16;
    s32 ang;
    s32 nn;
    s32 y;
    s32 x;
    s32 s;

    if (func_80033C54() != 0) {
        D_800B4DC8_curMonkey->unk220 = 0x32;
        return;
    }
    m1 = D_800B4DC8_curMonkey;
    if (m1->unk24C & 1) {
        m1->unk96++;
        n1 = m1->unk128;
        if (m1->unk96 >= n1) {
            spd = D_800B4DB0[m1->unk7C].unk4;
            m1->unk128 = 0;
            m1->unk96 = 0;
            m1->unk24C &= ~1;
        } else {
            d = n1 - m1->unk96;
            d = d * d;
            nn = n1 * n1;
            spd = D_800B4DB0[m1->unk7C].unk4 + D_800B4DB0[m1->unk7C].unk4 * (d << 2) / nn;
        }
        func_800A3820(&a, 0, 8);
        a.vx = D_800B4DC8_curMonkey->unk24;
        a.vy = D_800B4DC8_curMonkey->unk28;
        a.vz = D_800B4DC8_curMonkey->unk2C;
        b = a;
        func_800A3820(&w, 0, 8);
        w.vx = -D_800B4DC8_curMonkey->unk60 / 16;
        w.vz = -D_800B4DC8_curMonkey->unk64 / 16;
        a = w;
        func_8006E13C(&b, &a, 0);
        goto apply;
    }
    if (m1->unk78 == 0x3D) {
        spd = D_800B4DB0[m1->unk7C].unk4 * 6;
        x = D_800B4DB0[m1->unk7C].unk4 * 2 + m1->unk96 * 3;
        if (x < spd) {
            spd = x;
        }
        goto apply;
    }
    if (m1->unk78 == 0x3E) {
        n2 = m1->unk96 - 10;
        spd = (m1->unk128 - n2) * D_800B4DB0[m1->unk7C].unk4 / m1->unk128;
        goto apply;
    }
    if (func_80033A0C() != 0) {
        spd = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk4;
    } else {
        m2 = D_800B4DC8_curMonkey;
        if (m2->unk78 == 0x1E) {
            spd = 0x168;
            if ((m2->unk24C >> 2) & 1) {
                goto post;
            }
            if (m2->unk24B & 1) {
                spd = D_800B4DB0[m2->unk7C].unk4 * 120 / 100;
            } else if (m2->unk230 < 0xB4) {
                t16 = D_800B4DB0[m2->unk7C].unk4;
                y = t16;
                spd = y / 10;
            } else {
                goto l20;
            }
        } else if (m2->unk78 == 0x20) {
        l20:
            spd = func_8002FB70(D_800AEC40 * 6) * 50 / 4096 + 0xF0;
        } else if (m2->unk78 == 0x1A || m2->unk78 == 0x35) {
            if (func_80033A0C() != 0) {
                spd = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk4 * 2;
            } else {
                spd = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk2 * 80 / 100;
            }
        } else if (m2->unk79 == 1) {
            n3 = m2->unk20C;
            if (n3 >= 0x259) {
                n3 = 0x258;
            }
            ang = (n3 << 12) / 2400;
            s = func_8002FC40(ang) < 0 ? 0 : func_8002FC40(ang);
            t16 = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk4;
            spd = t16 + t16 / 2 * s / 4096;
        } else {
            spd = 0;
            if (m2->unk79 == 0) {
                spd = D_800B4DB0[m2->unk7C].unk2;
            }
        }
    }
post:
    if (func_80033C20() != 0) {
        spd = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk2 * 2;
    } else if (D_800B4DC8_curMonkey->unk78 == 9) {
        t16 = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk4;
        spd = t16 / 2;
    }
    m3 = D_800B4DC8_curMonkey;
    if (m3->unk120 > 0) {
        spd = spd * 40 / 100;
    } else if (m3->unk94 > 0) {
        if (m3->unk79 == 1) {
            spd = spd * 85 / 100;
        } else {
            spd = spd / 5;
        }
    }
apply:
    D_800B4DC8_curMonkey->unk70 = D_800B4DC8_curMonkey->unk68;
    m4 = D_800B4DC8_curMonkey;
    if (m4->unk78 == 9) {
        m4->unk70.vz = 0;
        m4->unk70.vx = 0;
    }
    m5 = D_800B4DC8_curMonkey;
    m5->unk70.vx = m5->unk70.vx * spd / 32768;
    m5->unk70.vy = m5->unk70.vy * spd / 32768;
    m5->unk70.vz = m5->unk70.vz * spd / 32768;
    if (m5->unk78 == 3 || m5->unk78 == 8 || m5->unk78 == 0xC || m5->unk78 == 0x24) {
        D_800B4DC8_curMonkey->unk220 = spd * 74 / 100;
    } else {
        m5->unk220 = spd;
    }
}
