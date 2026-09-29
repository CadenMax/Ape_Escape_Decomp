#include "ctx.h"

typedef struct Monkey {
    u8 pad0[0x60];
    SVECTOR unk60;
    u8 pad68[0x78 - 0x68];
    u8 unk78;
    u8 pad79[0x94 - 0x79];
    s16 unk94;
    u8 pad96[0x9C - 0x96];
    SVECTOR unk9C;
    u8 padA4[0xF2 - 0xA4];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x100 - 0xF6];
    VECTOR unk100;
    VECTOR unk110;
    s16 unk120;
    s16 unk122;
} Monkey;

extern Monkey *D_800B4DC8_curMonkey;

extern void func_80034854(void);
extern s32 func_80033C20(void);
extern void func_80034F18(s32, VECTOR *);
extern s32 func_80034960(VECTOR *, VECTOR *);
extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800344E8(VECTOR *, VECTOR *);
extern s32 func_800349D4(s32, s32);
extern void func_80030FC0(SVECTOR *, SVECTOR *);
int abs(int);

void func_8003C224(void) {
    SVECTOR r;
    SVECTOR save;
    VECTOR a;
    VECTOR b;
    s32 s;
    s32 d;
    s32 k;
    s32 diff;

    switch (D_800B4DC8_curMonkey->unk78) {
    case 2:
        s = 0x22;
        break;
    case 5:
    case 7:
    case 57:
    default:
        s = 0xAA;
        break;
    case 12:
    case 36:
        s = 0x16;
        break;
    }
    save = D_800B4DC8_curMonkey->unk60;
    func_80034854();
    if (func_80033C20() != 0) {
        D_800B4DC8_curMonkey->unk100.vx = save.vx;
        D_800B4DC8_curMonkey->unk100.vy = save.vy;
        D_800B4DC8_curMonkey->unk100.vz = save.vz;
        func_80034F18(D_800B4DC8_curMonkey->unkF2, &a);
        func_80034F18(D_800B4DC8_curMonkey->unkF4, &b);
        D_800B4DC8_curMonkey->unk110.vx = a.vx - b.vx;
        D_800B4DC8_curMonkey->unk110.vy = a.vy - b.vy;
        D_800B4DC8_curMonkey->unk110.vz = a.vz - b.vz;
        if ((s16)func_80034960(&D_800B4DC8_curMonkey->unk100, &D_800B4DC8_curMonkey->unk110) < -0xE66) {
            D_800B4DC8_curMonkey->unk110.vx = D_800B4DC8_curMonkey->unk110.vx * 11 / 10;
            D_800B4DC8_curMonkey->unk110.vz = D_800B4DC8_curMonkey->unk110.vx * 9 / 10;
        }
        func_800301D0(&D_800B4DC8_curMonkey->unk110, &D_800B4DC8_curMonkey->unk110);
        d = abs(func_800344E8(&D_800B4DC8_curMonkey->unk100, &D_800B4DC8_curMonkey->unk110));
        D_800B4DC8_curMonkey->unk122 = (d / 22 - 1 < 0) ? 0 : d / 22 - 1;
        D_800B4DC8_curMonkey->unk120 = (d / 22 - 1 < 0) ? 0 : d / 22 - 1;
        D_800B4DC8_curMonkey->unk60 = save;
    } else {
        k = -func_800349D4(save.vz, save.vx);
        diff = -func_800349D4(D_800B4DC8_curMonkey->unk60.vz, D_800B4DC8_curMonkey->unk60.vx) - k;
        if (diff > 0x800) {
            diff -= 0x1000;
        } else if (diff < -0x800) {
            diff += 0x1000;
        }
        D_800B4DC8_curMonkey->unk94 = abs(diff / s);
        if (diff > 0) {
            r.vx = 0;
            r.vy = s;
            r.vz = 0;
        } else {
            r.vx = 0;
            r.vy = -s;
            r.vz = 0;
        }
        func_80030FC0(&r, &D_800B4DC8_curMonkey->unk9C);
        D_800B4DC8_curMonkey->unk60 = save;
    }
}
