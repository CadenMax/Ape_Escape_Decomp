#include "ctx.h"
#include "monkey.h"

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

    switch (D_800B4DC8_curMonkey->action) {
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
    save = D_800B4DC8_curMonkey->dir;
    func_80034854();
    if (func_80033C20() != 0) {
        D_800B4DC8_curMonkey->turnFrom.vx = save.vx;
        D_800B4DC8_curMonkey->turnFrom.vy = save.vy;
        D_800B4DC8_curMonkey->turnFrom.vz = save.vz;
        func_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &a);
        func_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &b);
        D_800B4DC8_curMonkey->turnTo.vx = a.vx - b.vx;
        D_800B4DC8_curMonkey->turnTo.vy = a.vy - b.vy;
        D_800B4DC8_curMonkey->turnTo.vz = a.vz - b.vz;
        if ((s16)func_80034960(&D_800B4DC8_curMonkey->turnFrom, &D_800B4DC8_curMonkey->turnTo) < -0xE66) {
            D_800B4DC8_curMonkey->turnTo.vx = D_800B4DC8_curMonkey->turnTo.vx * 11 / 10;
            D_800B4DC8_curMonkey->turnTo.vz = D_800B4DC8_curMonkey->turnTo.vx * 9 / 10;
        }
        func_800301D0(&D_800B4DC8_curMonkey->turnTo, &D_800B4DC8_curMonkey->turnTo);
        d = abs(func_800344E8(&D_800B4DC8_curMonkey->turnFrom, &D_800B4DC8_curMonkey->turnTo));
        D_800B4DC8_curMonkey->turnTotal = (d / 22 - 1 < 0) ? 0 : d / 22 - 1;
        D_800B4DC8_curMonkey->turnLeft = (d / 22 - 1 < 0) ? 0 : d / 22 - 1;
        D_800B4DC8_curMonkey->dir = save;
    } else {
        k = -func_800349D4(save.vz, save.vx);
        diff = -func_800349D4(D_800B4DC8_curMonkey->dir.vz, D_800B4DC8_curMonkey->dir.vx) - k;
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
        func_80030FC0(&r, (SVECTOR *)&D_800B4DC8_curMonkey->mat);
        D_800B4DC8_curMonkey->dir = save;
    }
}
