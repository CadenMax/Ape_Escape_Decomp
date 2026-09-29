#include "ctx.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

typedef struct Unk4DC8 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x4A - 0x30];
    s16 unk4A;
    u8 pad4C[0x70 - 0x4C];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[2];
    u8 unk78;
    u8 pad79[2];
    u8 unk7B;
    u8 unk7C;
    u8 pad7D[0x8E - 0x7D];
    s16 unk8E;
    u8 pad90[0xBC - 0x90];
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    u8 padC8[0xEC - 0xC8];
    u16 unkEC;
    u8 padEE[4];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x15C - 0xF6];
    s32 unk15C;
    u8 pad160[0x214 - 0x160];
    s32 unk214;
    u8 pad218[0x220 - 0x218];
    s16 unk220;
    s8 unk222;
    u8 pad223[0x230 - 0x223];
    s32 unk230;
    s32 unk234;
    u8 pad238[4];
    s32 unk23C;
    s16 unk240;
    u8 pad242[0x248 - 0x242];
    union {
        u32 w;
        u8 b[4];
    } unk248;
    u32 unk24C;
} Unk4DC8;

typedef struct Unk4DB8 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk4DB8;

typedef struct Unk4DC0 {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0xC];
} Unk4DC0;

typedef struct {
    u32 unk0;
} Gfx;

extern Unk4DC8 *D_800B4DC8_curMonkey;
extern Unk4DB8 *D_800B4DB8;
extern Unk4DC0 *D_800B4DC0;
extern Gfx D_800EC410;
extern u32 D_800AEC40;
extern s8 D_800AECE8[];
extern s8 D_800AECEC[];
extern s16 D_800AECE0[];
extern s16 D_800B8D60;
extern s16 D_800B8D62;

extern void func_80039118(void);
extern u16 func_80032E50(void);
extern s32 func_8003388C(s16, s32);
extern void func_800350A0(s16);
extern void func_80034854(void);
extern void func_8003B9E0(void);
extern void func_80038FF8(void);
extern s32 Vec_Distance_800346A4(s32 *, s32 *);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Monkey_SelectNode_8003B094(s16, s16);
extern s32 func_80033A0C(void);
extern s32 func_80033C00(void);
extern void func_8003C224(void);
extern void func_80035E8C(void);
extern void func_80036CA4(void);
extern s32 func_80033A5C(void);
extern s32 func_8003475C(s32 *, s32 *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_80043420(s32, s32, s32);
extern void func_800347F8(void);
extern void func_8003CC5C(s32);
extern void func_8003CD44(s32);
extern s32 func_800374D8(void);
extern void func_800331D0(void);

void func_8003CDA4(void) {
    s32 m;
    s16 k;
    s16 r;
    u16 old;
    s32 a;
    s32 s;
    s32 sA;
    s32 sB;
    s32 sC;
    s32 c;
    s32 cc;
    s32 p;
    s16 h;
    s16 t;

    D_800B4DC8_curMonkey->unk230++;
    D_800B4DC8_curMonkey->unk24C &= ~4;
    if (D_800B4DC8_curMonkey->unk230 < 30) {
        D_800B4DC8_curMonkey->unk248.w |= 0x80000000;
        return;
    }
    D_800B4DC8_curMonkey->unk248.w &= 0x7FFFFFFF;
    if (D_800B4DC8_curMonkey->unk8E < 1000) {
        func_80039118();
    }
    if (D_800B4DC8_curMonkey->unk8E <= 400) {
        if (!(D_800B4DC8_curMonkey->unk248.b[3] & 1)) {
            D_800B4DC8_curMonkey->unk78 = 30;
            D_800B4DC8_curMonkey->unk248.w |= 0x1000000;
            D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->unkF2;
            k = func_80032E50() % D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unkB;
            r = func_8003388C(D_800B4DC8_curMonkey->unkF2, k);
            old = D_800B4DC8_curMonkey->unkF2;
            if (r == D_800B4DC8_curMonkey->unkF4) {
                D_800B4DC8_curMonkey->unkF2 = func_8003388C(D_800B4DC8_curMonkey->unkF2, (k + 1) % D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unkB);
            } else {
                D_800B4DC8_curMonkey->unkF2 = r;
            }
            func_800350A0(r);
            D_800B4DC8_curMonkey->unkF4 = old;
            goto end;
        }
        func_80034854();
        func_8003B9E0();
        func_80038FF8();
        if (Vec_Distance_800346A4(&D_800B4DC8_curMonkey->unkBC, &D_800B4DC8_curMonkey->unk24) < D_800B4DC8_curMonkey->unk220) {
            Sound_StopLoop_800881A8(0x6050, D_800B4DC8_curMonkey->unk15C);
            Monkey_SelectNode_8003B094(1, 1);
            if (func_80033A0C() != 0) {
                D_800B4DC8_curMonkey->unk4A = -0x4000;
            } else {
                D_800B4DC8_curMonkey->unk4A = -0x8000;
            }
            if (D_800B4DC8_curMonkey->unk78 != 9 && func_80033C00() == 0) {
                func_8003C224();
            }
            D_800B4DC8_curMonkey->unk8E = 1000;
            func_80035E8C();
            func_80036CA4();
            return;
        }
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
        goto end;
    }
    if (D_800B4DC8_curMonkey->unk78 == 0x20) {
        func_80038FF8();
        if (func_80033A5C() == 0) {
            D_800B4DC8_curMonkey->unk78 = 30;
        }
    }
    if (D_800B4DC8_curMonkey->unk230 < 240) {
        D_800B4DC8_curMonkey->unkBC = D_800B4DC8_curMonkey->unk24;
        D_800B4DC8_curMonkey->unkC0 = D_800B4DC8_curMonkey->unk28 - 3000;
        D_800B4DC8_curMonkey->unkC4 = D_800B4DC8_curMonkey->unk2C;
    } else {
        D_800B4DC8_curMonkey->unk214 = func_8003475C(&D_800B4DC8_curMonkey->unk24, &D_800B4DC8_curMonkey->unkBC);
        if (D_800EC410.unk0 % 300 == 0) {
            m = func_80032E50() * func_80032E50();
            if (m % 300 == 0) {
                D_800AECE8[D_800B4DC8_curMonkey->unk7B] = -D_800AECE8[D_800B4DC8_curMonkey->unk7B];
                if (D_800AECE8[D_800B4DC8_curMonkey->unk7B] == -1) {
                    sA = D_800B4DC8_curMonkey->unk240 * (func_8002FB70((D_800AEC40 * 5) & 0xFFF) + 0x1000) / 8192;
                    D_800B4DC8_curMonkey->unkBC = D_800B4DC8_curMonkey->unk234 + sA * func_8002FB70((D_800AEC40 * 5) & 0xFFF) / 4096;
                    D_800B4DC8_curMonkey->unkC0 = D_800B4DB8->unk28 - 500;
                    D_800B4DC8_curMonkey->unkC4 = D_800B4DC8_curMonkey->unk23C + sA * func_8002FC40((D_800AEC40 * 5) & 0xFFF) / 4096;
                }
            }
        }
        if (D_800AECE8[D_800B4DC8_curMonkey->unk7B] == 1) {
            if (D_800B4DC8_curMonkey->unk240 > func_8003475C(&D_800B4DC8_curMonkey->unk234, &D_800B4DB8->unk24)) {
                m = func_80032E50() * func_80032E50();
                if (m % 600 == 0) {
                    D_800AECEC[D_800B4DC8_curMonkey->unk7B] = -D_800AECEC[D_800B4DC8_curMonkey->unk7B];
                }
                D_800B4DC8_curMonkey->unkBC = D_800B4DB8->unk24 +
                    func_8002FB70(D_800AECEC[D_800B4DC8_curMonkey->unk7B] * D_800AEC40 * 30) * 1500 / 4096;
                D_800B4DC8_curMonkey->unkC0 = MIN(D_800B4DB8->unk28,
                    func_80043420(D_800B4DC8_curMonkey->unkBC, D_800B4DC8_curMonkey->unkC0, D_800B4DC8_curMonkey->unkC4)) - 500;
                D_800B4DC8_curMonkey->unkC4 = D_800B4DB8->unk2C +
                    func_8002FC40(D_800AECEC[D_800B4DC8_curMonkey->unk7B] * D_800AEC40 * 30) * 1500 / 4096;
            } else {
                sB = D_800B4DC8_curMonkey->unk240 / 2 +
                    D_800B4DC8_curMonkey->unk240 * (func_8002FB70(D_800AEC40 & 0xFFF) + 0x1000) / 16384;
                D_800B4DC8_curMonkey->unkBC = D_800B4DC8_curMonkey->unk234 + sB * func_8002FB70((D_800AEC40 * 30) & 0xFFE) / 4096;
                D_800B4DC8_curMonkey->unkC0 = MIN(D_800B4DB8->unk28,
                    func_80043420(D_800B4DC8_curMonkey->unkBC, D_800B4DC8_curMonkey->unkC0, D_800B4DC8_curMonkey->unkC4)) - 300;
                D_800B4DC8_curMonkey->unkC4 = D_800B4DC8_curMonkey->unk23C + sB * func_8002FC40((D_800AEC40 * 30) & 0xFFE) / 4096;
            }
        } else {
            D_800B4DC8_curMonkey->unk24C |= 4;
            if (D_800B4DC8_curMonkey->unk214 < 200) {
                m = func_80032E50() * func_80032E50();
                a = m % 4096;
                cc = func_8002FB70(a);
                h = D_800B4DC8_curMonkey->unk240;
                sC = h / 2 + h * (cc % 4096 + 0x1000) / 16384;
                D_800B4DC8_curMonkey->unkBC = D_800B4DC8_curMonkey->unk234 + sC * func_8002FB70(a) / 4096;
                D_800B4DC8_curMonkey->unkC0 = D_800B4DB8->unk28 - 500;
                D_800B4DC8_curMonkey->unkC4 = D_800B4DC8_curMonkey->unk23C + sC * func_8002FC40(a) / 4096;
            }
        }
    }
    func_800347F8();
    func_8003B9E0();
    if (D_800B4DC8_curMonkey->unk214 > 100) {
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
    }
    if (D_800B4DC8_curMonkey->unk230 < 240) {
        D_800B4DC8_curMonkey->unk28 -= 5;
    } else {
        s = func_8002FC40(D_800AEC40 * 4096 / 80);
        c = func_8002FC40(D_800AEC40 * 4096 / 40);
        p = func_8002FC40((D_800AEC40 - 1) * 4096 / 40);
        D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72 + (s * 30 / 4096 + 60) * (c - p) / 4096;
    }
    D_800B4DC8_curMonkey->unk28 = MIN(D_800B4DC8_curMonkey->unk28,
        func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C));
    if (D_800B4DC8_curMonkey->unk230 < 240) {
        func_8003CC5C(0x71);
    }
    if (D_800B4DC8_curMonkey->unk222 > 0 && D_800AECE0[D_800B4DC8_curMonkey->unk7C] != 100) {
        func_8003CD44(D_800AECE0[D_800B4DC8_curMonkey->unk7C]);
    }
    if (func_80033A5C() == 0) {
        if (((D_800B4DC8_curMonkey->unk248.w >> 23) & 1) && (t = func_800374D8()) != 100) {
            D_800AECE0[D_800B4DC8_curMonkey->unk7C] = t;
            func_8003CD44(t);
        } else {
            func_800331D0();
        }
    }
end:
    D_800B8D60 = D_800B4DC8_curMonkey->unk24;
    D_800B8D62 = D_800B4DC8_curMonkey->unk2C;
}
