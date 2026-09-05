#include "ctx.h"

typedef struct {
    s32 unk000[0x56];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
} UnkPad;

extern UnkPad D_800E53E0;
extern s32 D_80136B44;
extern s32 D_80136B48;
extern s32 D_80136B4C;
extern s32 D_80136FDC;
extern s32 D_80136FE0;
extern s32 D_80136FE4;
extern char D_80136ACC[];
extern char D_80136AE4[];
extern char D_80136AF8[];
extern char D_80136B18[];
extern char D_80136B28[];

extern void func_8008C4A0(s32, s32);
extern void func_8008C7D0();
extern s32 func_800878D0(s32);
extern void func_800870A8(s32);
extern void func_800863BC(s32, s32);
extern void func_800A350C(s32);
extern void func_80088620(s32, s32 *, s32 *);

s32 func_8013684C(void) {
    s32 temp;

    func_8008C4A0(0x82, 0x46);
    func_8008C7D0(D_80136B18);
    func_8008C4A0(0x82, 0xB4);
    func_8008C7D0(D_80136B28);
    func_8008C4A0(0x82, 0xC4);
    func_8008C7D0(D_80136ACC);
    func_8008C4A0(0x82, 0xD2);
    func_8008C7D0(D_80136AE4);
    if (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x800) {
        func_800878D0(2);
        D_80136B4C = 0;
        func_800870A8(1);
        return 0;
    }
    if (D_800E53E0.unk168 & 0x1000) {
        func_800878D0(0);
        temp = D_80136B44 - 1;
        D_80136B44 = temp;
        if (temp < 0xAC) {
            D_80136B44 = 0xC4;
        }
    } else if (D_800E53E0.unk168 & 0x4000) {
        func_800878D0(0);
        temp = D_80136B44 + 1;
        D_80136B44 = temp;
        if (temp >= 0xC5) {
            D_80136B44 = 0xAC;
        }
    } else if (D_800E53E0.unk168 & 8) {
        if (D_80136B48 != 0) {
            func_800863BC(0x7F, 0x30);
        } else {
            func_800863BC(0x7F, 0);
        }
        D_80136B48 = D_80136B48 == 0;
    } else if (D_800E53E0.unk168 & 0x80) {
        D_80136FE4 = func_800878D0(D_80136B44);
    } else if (D_800E53E0.unk168 & 0x20) {
        D_80136FE4 = func_800878D0(D_80136B44);
    } else if (D_800E53E0.unk168 & 0x100) {
        func_800A350C(0);
    }
    func_80088620(D_80136B44, &D_80136FDC, &D_80136FE0);
    func_8008C4A0(0x82, 0x82);
    func_8008C7D0(D_80136AF8, D_80136B44, D_80136FDC, D_80136FE0, D_80136FE4);
    return 0;
}
