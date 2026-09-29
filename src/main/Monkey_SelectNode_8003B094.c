#include "ctx.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0xB - 0x4];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} UnkB4DC0;

typedef struct UnkB4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 unk79;
    u8 pad7A[0xE6 - 0x7A];
    s16 unkE6;
    u8 padE8[0xEC - 0xE8];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2[6];
    u8 padFE[0x176 - 0xFE];
    s16 unk176[(0x1DA - 0x176) / 2];
    u8 unk1DA[0x248 - 0x1DA];
    u32 unk248;
} UnkB4DC8;

extern UnkB4DC0 *D_800B4DC0;
extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern u8 D_800A4A7C[];

extern void func_800339AC(void);
extern void Monkey_NextGoal_8003ADBC(void);
extern void func_80038074(s16);
extern void func_8003AC74(s16);
extern s32 func_80038A3C(s16, s16);
extern s32 func_80038ABC(s16, s16);
extern s32 func_80033A0C(void);
extern s32 func_80035624(void);
extern s32 func_8003388C(s16, s16);
extern u16 func_80032E50(void);
extern void func_800355FC(void);
extern void func_80036404(void);
extern void func_800350A0(s16);
extern void func_80040DB0(s16);
extern void func_8003B694(s16, s16);
extern void func_800A3800(u8 *, s16);

// Picks the current monkey's next navigation node toward (arg0, arg1); its path
// is kept in +0xF2[6]. A failure prints "select node failed(%d)".
u8 Monkey_SelectNode_8003B094(s16 arg0, s16 arg1) {
    u16 sp10[6];
    s32 sp20[10];
    s32 i;
    s32 best;
    s32 bestVal;
    s32 count;
    s32 t;
    s16 old;
    u8 ret;
    u8 flag;

    ret = 1;
    old = D_800B4DC8_curMonkey->unkF2[0];
    for (i = 0; i < 6; i++) {
        sp10[i] = D_800B4DC8_curMonkey->unkF2[i];
    }
    if (((D_800B4DC8_curMonkey->unk248 >> 27) & 1) &&
        D_800B4DC8_curMonkey->unkF2[0] == D_800B4DC8_curMonkey->unkE6) {
        func_800339AC();
        Monkey_NextGoal_8003ADBC();
    }
    func_80038074(D_800B4DC8_curMonkey->unkF2[0]);
    func_8003AC74(D_800B4DC8_curMonkey->unkF2[0]);
    if (D_800B4DC8_curMonkey->unk79 == 0) {
        if (func_80038A3C(arg0, 1) == 0) {
            func_80038ABC(arg0, 1);
        }
    } else {
        if (func_80033A0C() != 0) {
            arg1 = 1;
        }
        if (func_80038A3C(arg0, arg1) != 0 ||
            (func_80033A0C() == 0 && D_800B4DC8_curMonkey->unk78 != 0x3D &&
             func_80038ABC(arg0, 1) != 0)) {
            if (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF2[1]].unk0 & 0x10000) && arg1 != 1 &&
                func_80035624() != 0) {
                bestVal = 0x40000000;
                func_8003AC74(D_800B4DC8_curMonkey->unkF2[1]);
                best = -1;
                func_80038074(D_800B4DC8_curMonkey->unkF2[1]);
                count = 0;
                for (i = 0; i < D_800B4DC0[D_800B4DC8_curMonkey->unkF2[1]].unkB; i++) {
                    if (func_8003388C(D_800B4DC8_curMonkey->unkF2[1], i) != D_800B4DC8_curMonkey->unkF2[0] &&
                        func_8003388C(D_800B4DC8_curMonkey->unkF2[1], i) != D_800B4DC8_curMonkey->unkEC &&
                        D_800B4DC8_curMonkey->unk1DA[i] == 0) {
                        t = D_800B4DC8_curMonkey->unk176[i];
                        if (t < bestVal) {
                            bestVal = t;
                            best = i;
                        } else if (count < 10) {
                            sp20[count] = i;
                            count++;
                        }
                    }
                }
                if (best != -1) {
                    D_800B4DC8_curMonkey->unkF2[0] = func_8003388C(D_800B4DC8_curMonkey->unkF2[1], best);
                    func_800355FC();
                } else if (count > 0) {
                    D_800B4DC8_curMonkey->unkF2[0] = func_8003388C(
                        D_800B4DC8_curMonkey->unkF2[1], sp20[func_80032E50() % count]);
                    func_800355FC();
                } else {
                    for (i = 0; i < 6; i++) {
                        D_800B4DC8_curMonkey->unkF2[i] = sp10[i];
                    }
                    ret = 0;
                    func_80036404();
                }
            }
        } else if (D_800B4DC8_curMonkey->unk78 == 0x3D) {
            func_800350A0(func_8003388C(D_800B4DC8_curMonkey->unkF2[0], 0));
            ret = 1;
        } else {
            ret = 0;
        }
    }
    flag = ret;
    if (old != D_800B4DC8_curMonkey->unkF2[0]) {
        func_80040DB0(D_800B4DC8_curMonkey->unkF2[1]);
    }
    if (flag != 0) {
        func_8003B694(D_800B4DC8_curMonkey->unkF2[1], D_800B4DC8_curMonkey->unkF2[0]);
    }
    if (arg1 != 0 && flag == 0) {
        func_800A3800(D_800A4A7C, old);
    }
    return ret;
}
