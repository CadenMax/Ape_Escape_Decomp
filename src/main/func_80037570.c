#include "ctx.h"

typedef struct UnkAEA20 {
    s32 unk0;
    u32 unk4;
} UnkAEA20;

typedef union U248 {
    u32 w;
    u8 b[4];
} U248;

typedef struct UnkB4DC8 {
    char pad0[0x78];
    u8 unk78;
    u8 unk79;
    char pad7A[0x94 - 0x7A];
    s16 unk94;
    char pad96[0xEC - 0x96];
    s16 unkEC;
    char padEE[0x20C - 0xEE];
    s32 unk20C;
    char pad210[0x222 - 0x210];
    s8 unk222;
    char pad223[0x228 - 0x223];
    u32 unk228;
    char pad22C[0x248 - 0x22C];
    U248 unk248;
} UnkB4DC8;

typedef struct UnkEC410 {
    char pad0[0x8134];
    u8 unk8134;
} UnkEC410;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkAEA20 D_800AEA20_monkeyActionInfo[];
extern UnkEC410 D_800EC410;

extern void func_800331D0(void);
extern u16 func_80032E50(void);
extern s32 func_80033240(s32 a);
extern s32 func_80033C20(void);
extern s32 func_80033A5C(void);
extern s32 func_80033A0C(void);
extern s32 func_80036CF0(void);
extern s32 func_80033C54(void);
extern s32 func_800373AC(void);
extern void func_80039268(void);

void func_80037570(void) {
    u16 rnd;
    u8 flag;
    u8 cond;
    u8 c;

    c = D_800B4DC8_curMonkey->unk78;
    flag = 0;
    if (c == 0xC || c == 0x24) {
        flag = 1;
    }
    if ((D_800B4DC8_curMonkey->unk248.w >> 20) & 1) {
        return;
    }
    if (D_800B4DC8_curMonkey->unk79 == 0) {
        D_800B4DC8_curMonkey->unk248.b[1] = 0;
    }
    if (func_80033A0C() != 0 && D_800EC410.unk8134 != 3) {
        if (D_800B4DC8_curMonkey->unk78 == 0xB) {
            func_800331D0();
        } else {
            func_80033240(0xB);
        }
        return;
    }
    D_800B4DC8_curMonkey->unk79 = 1;
    cond = (u32)(D_800B4DC8_curMonkey->unk20C - 300) < 1201;
    if (func_80033A0C() == 0 && D_800B4DC8_curMonkey->unk78 == 0xB && cond != 0) {
        func_800331D0();
    } else if (((D_800B4DC8_curMonkey->unk248.w >> 26) & 1) && cond != 0) {
        func_80033240(0xB);
    } else if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 3) & 1) &&
               D_800B4DC8_curMonkey->unk222 > 0) {
        func_800331D0();
    } else {
        if (func_80036CF0() != 0) {
            goto flagcheck;
        }
        if (func_80033A5C() != 0) {
            c = D_800B4DC8_curMonkey->unk78;
            if (c == 3 || c == 8) {
                return;
            }
        }
        if (((D_800B4DC8_curMonkey->unk248.w >> 23) & 1) && D_800B4DC8_curMonkey->unk78 == 3 &&
            func_800373AC() != 100) {
            return;
        }
        c = D_800B4DC8_curMonkey->unk78;
        if (c == 8 || c == 0x23 || c == 0x39 || D_800B4DC8_curMonkey->unk94 > 0) {
            func_80033240(3);
        } else {
            rnd = func_80032E50() % 100;
            if (rnd < 30) {
                func_80033240(8);
            } else {
                func_80033240(3);
            }
        }
    }
    if (func_80033C54() == 0) {
        c = D_800B4DC8_curMonkey->unk78;
        if (c != 9 && c != 0x1A && c != 0x35 && !(D_800B4DC8_curMonkey->unk228 & 0x200) &&
            func_80033A0C() == 0) {
            D_800B4DC8_curMonkey->unkEC = -1;
        }
    }
flagcheck:
    if (flag != 0 && func_80033C20() == 0) {
        func_80039268();
    }
}
