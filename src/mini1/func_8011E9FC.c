#include "ctx.h"

extern s16 D_800BCE3A;
extern s16 D_800BCE3E;
extern s16 D_800BCE42;
extern s16 D_800BCEE8;
extern u16 D_800BCEF8;
extern u8 *D_800BCF04;
extern u8 *D_800BCF08;
extern void func_80134340(s32, s32);
extern s32 func_80133714(s32);
extern void func_8012C4F8(s32);
extern s16 func_801334E0(s32, u8 *);
extern void func_801342A0(s32);
extern s32 func_80133C00(s32, s32);

void func_8011E9FC(s16 arg0) {
    s16 r;
    u8 *p;

    if (D_800BCE3A >= 0) {
        func_80134340(D_800BCE3A, 0);
        while (func_80133714(D_800BCE3A) < 0) {
            func_8012C4F8(0);
        }
    }
    D_800BCEF8 = 0x2000;
    D_800BCEE8 = 0;
    if (arg0 >= 0) {
        if (arg0 == 0) {
            p = D_800BCF08 + ((s32 *)D_800BCF08)[3];
        } else {
            p = D_800BCF04 + ((s32 *)D_800BCF04)[arg0 + 1];
        }
        D_800BCE3E = arg0;
        do {
            r = func_801334E0(D_800BCE42, p);
            D_800BCE3A = r;
        } while (r < 0);
        func_801342A0(r);
        while (func_80133C00(D_800BCE3A, (s16)D_800BCEF8 >> 7) < 0) {
            func_8012C4F8(0);
        }
    } else {
        D_800BCE3A = -1;
        D_800BCE3E = -1;
    }
}
