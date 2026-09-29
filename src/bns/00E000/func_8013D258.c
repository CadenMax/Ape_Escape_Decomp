#include "ctx.h"

extern s16 D_8013AF7E;
extern s16 D_800E3944;
extern s32 D_8013F2C4;
extern s32 D_8013F2B8;
extern s32 D_8013F2C0;
extern s16 D_8013F614[];
extern s16 D_8013F62C[];
extern u16 D_8013F644[];
extern void func_8013FF2C(s32);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void func_8013E2B0(void);
extern s32 func_8013E32C(void);
extern void func_8014019C(void);
extern s32 func_80139F20(void);
extern void func_80136554(s32, s32, s32, s32);
extern void func_8013CD3C(s32, s32);
extern s32 func_8013A418(void);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8013ED44(void);

s32 func_8013D258(void) {
    s32 r;
    s32 i;

    switch (D_8013AF7E) {
    case 19:
    case 28:
        func_8013FF2C(0);
        func_80139A54(4);
        func_80139A80();
        break;
    case 14:
        func_80139A54(4);
        func_80139A80();
        return 1;
    case 29:
        func_8013E2B0();
        if (func_8013E32C()) {
            return 1;
        }
        break;
    case 31:
    case 40:
        func_8014019C();
        r = func_80139F20();
        func_80136554(0x60, 0x50, 0xC0, 0x84);
        func_8013E2B0();
        if (r == 0) {
            break;
        }
        if (r == 2) {
            func_8013CD3C(0x1D, 1);
            break;
        }
        func_8013CD3C(0x20, 0);
        break;
    case 49:
        func_8014019C();
        func_80136554(0x60, 0x50, 0xC0, 0x84);
        func_8013E2B0();
        if (!func_8013A418()) {
            break;
        }
        Sound_PlaySE_800878D0(3);
        func_8013CD3C(0x1D, 1);
        break;
    case 34:
        if (++D_8013F2C4 >= 0x5B) {
            func_8013CD3C(0x1D, 1);
        } else if (D_8013F2B8 == 0) {
            D_8013F614[6] = D_8013F614[0] * D_8013F2C4 / 90;
        } else {
            for (i = 1; i < 6; i++) {
                D_8013F614[i] = D_8013F644[i] + D_8013F62C[i] * D_8013F2C4 / 90;
            }
            for (i = 7; i < 12; i++) {
                D_8013F614[i] = D_8013F644[i] - D_8013F62C[i] * D_8013F2C4 / 90;
            }
        }
    case 32:
    case 33:
        func_8014019C();
        func_80136554(0x60, 0x50, 0xC0, 0x84);
        func_8013E2B0();
        break;
    case 18:
    case 30:
        if (D_800E3944 != 11) {
            func_8013FF2C(0);
        } else {
            func_8014019C();
        }
        func_80139A54(4);
        func_80139A80();
        if (D_800E3944 != 11) {
            break;
        }
        if (!func_8013A418()) {
            break;
        }
        Sound_PlaySE_800878D0(3);
        return 1;
    case 21:
    case 48:
        func_8014019C();
        func_8013ED44();
        func_80139A54(4);
        func_80139A80();
        break;
    case 20:
    case 23:
    case 36:
    case 38:
    case 41:
    case 42:
    case 46:
    case 47:
        func_8014019C();
        func_80139A54(4);
        func_80139A80();
        if (!func_8013A418()) {
            break;
        }
        Sound_PlaySE_800878D0(3);
        return 1;
    case 24:
        func_8014019C();
        r = func_80139F20();
        func_80139A54(4);
        func_80139A80();
        if (r == 0) {
            break;
        }
        if (r == 2) {
            return 1;
        }
        func_8013CD3C(0x19, 0);
        return 0;
    case 26:
    case 37:
    case 39:
        func_8014019C();
        r = func_80139F20();
        func_80139A54(4);
        func_80139A80();
        if (r == 0) {
            break;
        }
        if (D_8013F2C0 != 0) {
            break;
        }
        if (r == 2) {
            return 1;
        }
        D_8013F2C0 = 1;
        break;
    case 25:
        func_8014019C();
        func_80139A54(4);
        func_80139A80();
        return 0;
    }
    return 0;
}
