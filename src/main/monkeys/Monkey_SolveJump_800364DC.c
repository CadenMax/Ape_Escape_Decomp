#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_NodePos_80034F18(s32, VECTOR *);
extern void Monkey_RestartAnim_800331D0(void);
extern s32 Vec_DistanceXZV_8003475C(VECTOR *, VECTOR *);
extern s32 Math_Angle_800349D4(s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_800303E0(s32);
extern void func_800301D0(VECTOR *, VECTOR *);
extern void Monkey_SpawnFootEffect_80038F20(void);

int abs(int);
#define ABS(x) abs(x)

void Monkey_SolveJump_800364DC(void) {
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

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &v);
    D_800B4DC8_curMonkey->dir.vx = -v.vx + D_800B4DC8_curMonkey->dest.vx;
    D_800B4DC8_curMonkey->dir.vy = 0;
    D_800B4DC8_curMonkey->dir.vz = D_800B4DC8_curMonkey->dest.vz - v.vz;
    D_800B4DC8_curMonkey->actionTime = 0;
    Monkey_RestartAnim_800331D0();
    D_800B4DC8_curMonkey->jumpStart.vx = D_800B4DC8_curMonkey->posX;
    D_800B4DC8_curMonkey->jumpStart.vy = D_800B4DC8_curMonkey->posY;
    D_800B4DC8_curMonkey->jumpStart.vz = D_800B4DC8_curMonkey->posZ;
    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &v);
    dy = D_800B4DC8_curMonkey->posY - v.vy;
    D_800B4DC8_curMonkey->toDest.vx = v.vx - D_800B4DC8_curMonkey->posX;
    D_800B4DC8_curMonkey->toDest.vy = 0;
    D_800B4DC8_curMonkey->toDest.vz = v.vz - D_800B4DC8_curMonkey->posZ;
    h = (u16)Vec_DistanceXZV_8003475C(&v, (VECTOR *)&D_800B4DC8_curMonkey->posX);
    if (dy >= 0 || ABS(dy) < 100) {
        if (h == 0) {
            a = 0x400;
        } else {
            if (ABS(dy) < 100) {
                dy = 0;
            }
            a = (Math_Angle_800349D4(dy, h) + 0x400) / 2;
        }
    } else {
        if (h == 0) {
            a = 0x400;
        } else {
            a = Math_Angle_800349D4(-dy, h);
            a = a * 70 / 100;
            if (a < 0x155) {
                a = 0x155;
            }
        }
    }
    if (a >= 0x3EA) {
        D_800B4DC8_curMonkey->actionLen = 30;
        D_800B4DC8_curMonkey->jumpVel.vz = 0;
        D_800B4DC8_curMonkey->jumpVel.vx = 0;
        D_800B4DC8_curMonkey->jumpVel.vy = -((dy + 0xA8C) << 12) / 30;
    } else {
        s = func_8002FB70(a);
        c = func_8002FC40(a);
        t = ABS(c * dy - s * h);
        if (t == 0) {
            D_800B4DC8_curMonkey->jumpVel.vz = 0;
            D_800B4DC8_curMonkey->jumpVel.vy = 0;
            D_800B4DC8_curMonkey->jumpVel.vx = 0;
        } else {
            k = func_800303E0((u32)(c * 1080000) / (u32)(t * 100)) * h / 60;
            k = k * 120 / 100;
            D_800B4DC8_curMonkey->jumpVel.vy = 0;
            D_800B4DC8_curMonkey->jumpVel.vx = D_800B4DC8_curMonkey->toDest.vx;
            D_800B4DC8_curMonkey->jumpVel.vz = D_800B4DC8_curMonkey->toDest.vz;
            func_800301D0(&D_800B4DC8_curMonkey->jumpVel, &D_800B4DC8_curMonkey->jumpVel);
            p = s * s / (c * 100);
            q = (h * 300) * h / t;
            D_800B4DC8_curMonkey->jumpVel.vx *= k;
            D_800B4DC8_curMonkey->jumpVel.vz *= k;
            D_800B4DC8_curMonkey->jumpVel.vy = -(func_800303E0(p * q) << 12);
            D_800B4DC8_curMonkey->actionLen = func_800303E0(t * 100 / (c * 300)) * 110 / 100;
        }
    }
    Monkey_SpawnFootEffect_80038F20();
}
