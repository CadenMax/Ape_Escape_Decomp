#include "ctx.h"

typedef struct Unk800E53E0 {
    u8 pad0[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;
extern char D_80136ABC[];
extern char D_80136ACC[];
extern char D_80136AE4[];
extern char D_80136AF8[];
extern s32 D_80136B44;
extern s32 D_80136B4C;
extern s32 D_80136FD0;
extern s32 D_80136FD4;
extern s32 D_80136FD8;

extern void func_8008C4A0(s32, s32);
extern void func_8008C7D0(char *, ...);
extern s32 func_800878D0(s32);
extern void func_800A350C(s32);
extern void func_80088620(s32, s32 *, s32 *);

s32 func_80136698(void) {
    s32 temp;

    func_8008C4A0(0x82, 0x46);
    func_8008C7D0(D_80136ABC);
    func_8008C4A0(0x82, 0xC4);
    func_8008C7D0(D_80136ACC);
    func_8008C4A0(0x82, 0xD2);
    func_8008C7D0(D_80136AE4);
    if (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x800) {
        func_800878D0(2);
        D_80136B4C = 0;
        return 0;
    }
    if (D_800E53E0.unk168 & 0x1000) {
        func_800878D0(0);
        temp = D_80136B44 - 1;
        D_80136B44 = temp;
        if (temp < 0) {
            D_80136B44 = 0xAB;
        }
    } else if (D_800E53E0.unk168 & 0x4000) {
        func_800878D0(0);
        temp = D_80136B44 + 1;
        D_80136B44 = temp;
        if (temp >= 0xAC) {
            D_80136B44 = 0;
        }
    } else if (D_800E53E0.unk168 & 0x80) {
        D_80136FD8 = func_800878D0(D_80136B44);
    } else if (D_800E53E0.unk168 & 0x20) {
        D_80136FD8 = func_800878D0(D_80136B44);
    } else if (D_800E53E0.unk168 & 0x100) {
        func_800A350C(0);
    }
    func_80088620(D_80136B44, &D_80136FD0, &D_80136FD4);
    func_8008C4A0(0x82, 0x82);
    func_8008C7D0(D_80136AF8, D_80136B44, D_80136FD0, D_80136FD4, D_80136FD8);
    return 0;
}
