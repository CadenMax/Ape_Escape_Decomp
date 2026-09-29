#include "ctx.h"

typedef struct {
    s16 active;
    u16 id;
    void *ptr;
} Slot;

typedef struct {
    u8 pad[0x158];
    u32 unk158;
    u8 pad15C[4];
    u32 unk160;
    u8 pad164[4];
    s32 unk168;
} Pad;

typedef struct {
    s16 x;
    s16 y;
    u8 text[0x20];
} Label;

extern s16 D_801391B0;
extern s16 D_801391B4;
extern s16 D_801391B6;
extern s16 D_801391BA;
extern s16 D_801391BC;
extern s16 D_801391BE;
extern u8 D_80139200[];
extern u8 D_801391EC[];
extern s8 D_80139180[];
extern u8 D_80139108[];
extern u8 D_80138FC8[];
extern Label D_80138F80[];
extern Slot D_80139368[];
extern Pad D_800E53E0;
extern s32 D_800E5548;

extern s32 func_80136A88(u8 *, s32);
extern s32 func_80136120(s32);
extern void func_80136000(s32, s32, s32, s32);
extern void func_80137C04(void);
extern void func_80137D40(void);
extern void func_80137EF8(void);
extern void func_80136160(s32, s32, s32, s32);
extern void func_80138978(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80136FF0(void);
extern void func_80137308(s32);

s32 func_801374DC(void) {
    s32 a;
    s32 b;
    u32 pad;

    a = func_80136A88(D_80139108, D_801391EC[D_801391BA]);
    b = func_80136A88(D_80138FC8, D_80139180[D_80139200[D_801391BA]]);
    func_80136000(a, 0xC0 - func_80136120(a) / 2, 0x18, 1);
    func_80136000(b, 0xC0 - func_80136120(b) / 2, 0x2A, 0);
    func_80137C04();
    func_80136000((s32)D_80138F80[0].text, D_80138F80[0].x, D_80138F80[0].y, 0);
    func_80136000((s32)D_80138F80[1].text, D_80138F80[1].x, D_80138F80[1].y, 0);
    func_80137D40();
    func_80137EF8();
    func_80136160(0xC, 0x40, 0x160, 0x90);
    func_80138978();
    if (D_801391B6 != 1) {
        return 0;
    }
    if (D_801391BE != 0) {
        if (D_801391BE > 0) {
            D_801391BE--;
        }
        if (D_801391BE < 0) {
            D_801391BE++;
        }
        if (abs(D_801391BE) == 15) {
            func_80136FF0();
        }
        return 0;
    }
    pad = D_800E53E0.unk160 & D_800E53E0.unk158;
    if (pad & 0x800) {
        Sound_PlaySE_800878D0(1);
        return -1;
    }
    if (pad & 0x20) {
        if (D_80139368[D_801391B0].active == 1) {
            Sound_PlaySE_800878D0(3);
            func_80137308(D_801391B0);
            return 0;
        }
        Sound_PlaySE_800878D0(0x30);
        return 0;
    }
    if (D_800E53E0.unk168 == 4) {
        if (--D_801391BA < 0) {
            D_801391BA = 0;
        } else {
            Sound_PlaySE_800878D0(0xB);
            D_801391BE = -0x1E;
        }
    }
    if (D_800E5548 == 8 && D_801391BE == 0 && D_80139200[D_801391BA + 1] <= D_801391BC) {
        D_801391BA++;
        Sound_PlaySE_800878D0(0xB);
        D_801391BE = 0x1E;
    }
    if (D_800E5548 == 0x8000) {
        if (--D_801391B0 < 0) {
            D_801391B0 = 0;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548 == 0x1000) {
        D_801391B0 -= 8;
        if (D_801391B0 < 0) {
            D_801391B0 += 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548 == 0x2000) {
        if (++D_801391B0 >= D_801391B4) {
            D_801391B0 = D_801391B4 - 1;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548 == 0x4000) {
        D_801391B0 += 8;
        if (D_801391B0 >= D_801391B4) {
            D_801391B0 -= 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    }
    return 0;
}
