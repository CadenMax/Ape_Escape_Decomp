#include "ctx.h"

typedef struct Monkey {
    u8 pad0[0x24];
    VECTOR unk24;
    u8 pad34[0x60 - 0x34];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[2];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x96 - 0x6E];
    s16 unk96;
    u8 pad98[0xBC - 0x98];
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    u8 padC8[0xF2 - 0xC8];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x128 - 0xF6];
    s16 unk128;
    u8 pad12A[2];
    VECTOR unk12C;
    VECTOR unk13C;
} Monkey;

extern Monkey *D_800B4DC8_curMonkey;

extern void func_80034F18(s32, VECTOR *);
extern void func_800331D0(void);
extern s32 func_8003475C(VECTOR *, VECTOR *);
extern s32 func_800349D4(s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_800303E0(s32);
extern void func_800301D0(VECTOR *, VECTOR *);
extern void func_80038F20(void);

int abs(int);
#define ABS(x) abs(x)

void func_800364DC(void) {
    VECTOR v;
    s32 dy;
    s32 a;
    s32 h;
    s32 s;
    s32 c;
    s32 t;
    s32 k;
    s32 p;
    s32 q;

    func_80034F18(D_800B4DC8_curMonkey->unkF4, &v);
    D_800B4DC8_curMonkey->unk60 = -v.vx + D_800B4DC8_curMonkey->unkBC;
    D_800B4DC8_curMonkey->unk62 = 0;
    D_800B4DC8_curMonkey->unk64 = D_800B4DC8_curMonkey->unkC4 - v.vz;
    D_800B4DC8_curMonkey->unk96 = 0;
    func_800331D0();
    D_800B4DC8_curMonkey->unk12C.vx = D_800B4DC8_curMonkey->unk24.vx;
    D_800B4DC8_curMonkey->unk12C.vy = D_800B4DC8_curMonkey->unk24.vy;
    D_800B4DC8_curMonkey->unk12C.vz = D_800B4DC8_curMonkey->unk24.vz;
    func_80034F18(D_800B4DC8_curMonkey->unkF2, &v);
    dy = D_800B4DC8_curMonkey->unk24.vy - v.vy;
    D_800B4DC8_curMonkey->unk68 = v.vx - D_800B4DC8_curMonkey->unk24.vx;
    D_800B4DC8_curMonkey->unk6A = 0;
    D_800B4DC8_curMonkey->unk6C = v.vz - D_800B4DC8_curMonkey->unk24.vz;
    h = (u16)func_8003475C(&v, &D_800B4DC8_curMonkey->unk24);
    if (dy >= 0 || ABS(dy) < 100) {
        if (h == 0) {
            a = 0x400;
        } else {
            if (ABS(dy) < 100) {
                dy = 0;
            }
            a = (func_800349D4(dy, h) + 0x400) / 2;
        }
    } else {
        if (h == 0) {
            a = 0x400;
        } else {
            a = func_800349D4(-dy, h);
            a = a * 70 / 100;
            if (a < 0x155) {
                a = 0x155;
            }
        }
    }
    if (a >= 0x3EA) {
        D_800B4DC8_curMonkey->unk128 = 30;
        D_800B4DC8_curMonkey->unk13C.vz = 0;
        D_800B4DC8_curMonkey->unk13C.vx = 0;
        D_800B4DC8_curMonkey->unk13C.vy = -((dy + 0xA8C) << 12) / 30;
    } else {
        s = func_8002FB70(a);
        c = func_8002FC40(a);
        t = ABS(c * dy - s * h);
        if (t == 0) {
            D_800B4DC8_curMonkey->unk13C.vz = 0;
            D_800B4DC8_curMonkey->unk13C.vy = 0;
            D_800B4DC8_curMonkey->unk13C.vx = 0;
        } else {
            k = func_800303E0((u32)(c * 1080000) / (u32)(t * 100)) * h / 60;
            k = k * 120 / 100;
            D_800B4DC8_curMonkey->unk13C.vy = 0;
            D_800B4DC8_curMonkey->unk13C.vx = D_800B4DC8_curMonkey->unk68;
            D_800B4DC8_curMonkey->unk13C.vz = D_800B4DC8_curMonkey->unk6C;
            func_800301D0(&D_800B4DC8_curMonkey->unk13C, &D_800B4DC8_curMonkey->unk13C);
            p = s * s / (c * 100);
            q = (h * 300) * h / t;
            D_800B4DC8_curMonkey->unk13C.vx *= k;
            D_800B4DC8_curMonkey->unk13C.vz *= k;
            D_800B4DC8_curMonkey->unk13C.vy = -(func_800303E0(p * q) << 12);
            D_800B4DC8_curMonkey->unk128 = func_800303E0(t * 100 / (c * 300)) * 110 / 100;
        }
    }
    func_80038F20();
}
