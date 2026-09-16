#include "ctx.h"

extern u8 *D_800BCEC4;
extern u8 *D_800BCF08;
extern u8 T_80100000[];
extern s16 D_800BCEC0;
extern s32 D_800BCE78;
extern s32 D_800BCE70;
extern s32 D_800BCE5C;
extern s32 D_800BCEFC;
extern s16 D_80179C2C[5];
extern void func_8010A094(void);
extern void func_8011F0D4(u8 *);
extern void func_8011F198(u8 *);
extern u8 *func_8011E4E0(u8 *, s32);
extern void func_80123760(void);
extern void func_80109B60(u8 *, s32);
extern void func_8011F930(void);
extern void func_801251F4(s32);
extern void func_8012C4F8(s32);
extern s32 func_80123710(s32);
extern void func_8011F2E0(s32);
extern void func_8012515C(s32);
extern void func_8011EB8C(s32);

void func_80109DA0(void) {
    u8 *m;
    s16 sel;
    s16 old;
    s32 btn;
    s32 prev;

    func_8010A094();
    if (D_800BCEC4 != 0) {
        func_8011F0D4(D_800BCEC4);
        D_800BCEC4 = 0;
    }
    if (D_800BCF08 != 0) {
        func_8011F198(D_800BCF08);
        D_800BCF08 = 0;
    }
    m = func_8011E4E0(T_80100000, 0);
    D_800BCEC0 = 0;
    func_80123760();
    sel = 0;
    D_800BCE78 = -1;
    D_800BCE70 = -1;
    D_800BCE5C = -1;
    func_80109B60(m, 0);
    for (;;) {
        func_8011F930();
        func_801251F4(0);
        func_8012C4F8(0);
        D_80179C2C[0] = 0;
        D_80179C2C[4] = 0;
        btn = func_80123710(0) | func_80123710(1);
        prev = D_800BCE5C;
        D_800BCE5C = btn;
        D_800BCEFC = btn & ~prev;
        old = sel;
        if (D_800BCEFC & 0x8000) {
            sel--;
            if (sel < 0) {
                sel = 3;
            }
        }
        if (D_800BCEFC & 0x2000) {
            sel++;
            if (sel >= 4) {
                sel = 0;
            }
        }
        if (D_800BCEFC & 0x860) {
            break;
        }
        if (old != sel) {
            func_8011F2E0(1);
            func_80109B60(m, sel);
        }
    }
    func_8012C4F8(0);
    func_8012515C(1);
    func_8011EB8C(0);
    func_8011F198(m);
    func_8011F2E0(0);
}
