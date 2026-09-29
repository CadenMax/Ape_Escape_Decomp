#include "ctx.h"

typedef struct Stick {
    u8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
} Stick;

typedef struct PadState {
    Stick stick[0x56];
    u32 unk158;
    u32 pad15C;
    u32 unk160;
    u8 pad164[0x170 - 0x164];
    s32 unk170;
    u8 pad174[0x1C0 - 0x174];
    s32 unk1C0;
} PadState;

typedef struct GameState {
    u8 pad0[0x8140];
    u8 unk8140;
    u8 unk8141;
    u16 unk8142;
} GameState;

extern PadState D_800E53E0;
extern GameState D_800EC410;
extern s32 D_80137830_subState;
extern s32 D_80137834_optionRow;
extern s32 D_800E55A0;
extern char D_80137778[];
extern char D_80137788[];
extern char D_801377A0[];
extern char D_801377B0[];
extern char D_801377B4[];
extern char D_801377C0[];
extern char D_801377CC[];
extern char D_801377DC[];
extern char D_801377E0[];
extern char D_801377E4[];
extern char D_801377F4[];
extern char D_80137808[];

extern void Sound_PlaySE_800878D0(s32);
extern void func_80087D3C(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8008CD40(s32, s32);
extern void func_8008CCDC(char *, ...);
extern void func_8005EF58(void);
extern void func_8005ECCC(void);

#define PRESSED(m) ((D_800E53E0.unk160 & D_800E53E0.unk158) & (m))

// "--- OPTION MENU ---" debug page printed with main's debug font: Action Stick
// (Subjective/Objective), Stereo Type, VIBRATION, Vibration TEST (prints
// "VibPow"), Remote VIB. Sub-state 4, which nothing in this module sets.
s32 Title_DebugOptionMenu_80136F6C(void) {
    s32 s;

    if (PRESSED(0x900)) {
        Sound_PlaySE_800878D0(2);
        D_80137830_subState = 0;
        return 0;
    }
    if (PRESSED(0x1000)) {
        Sound_PlaySE_800878D0(0);
        D_80137834_optionRow--;
    }
    if (PRESSED(0x4000)) {
        Sound_PlaySE_800878D0(0);
        D_80137834_optionRow++;
    }
    D_80137834_optionRow = (D_80137834_optionRow + 5) % 5;
    switch (D_80137834_optionRow) {
    case 0:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            if (D_800E53E0.unk1C0 == 0) {
                D_800E53E0.unk1C0 = 1;
            } else {
                D_800E53E0.unk1C0 = 0;
            }
        }
        break;
    case 1:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410.unk8142 ^= 1;
            func_80087D3C(D_800EC410.unk8142);
        }
        break;
    case 2:
        if (PRESSED(0x8000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410.unk8140 = !D_800EC410.unk8140;
        }
        if (PRESSED(0x2000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410.unk8140 = !D_800EC410.unk8140;
        }
        break;
    case 3:
        if (D_800E53E0.stick[D_800E53E0.unk170].unk3 >= 0x29) {
            Pad_Vibrate_8001418C(0, 1, 2);
        }
        if (D_800EC410.unk8140 != 0) {
            s = D_800E53E0.stick[D_800E53E0.unk170].unk1;
            if (s >= 11) {
                Pad_Vibrate_8001418C(1, s * 2, 2);
                func_8008CD40(200, 200);
                func_8008CCDC(D_80137778, s * 2);
            }
        }
        break;
    case 4:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410.unk8141 ^= 1;
        }
        break;
    }
    func_8008CD40(100, 0x3C);
    func_8008CCDC(D_80137788);
    func_8008CD40(100, 0x5A);
    func_8008CCDC(D_801377A0, D_80137834_optionRow == 0 ? 0x3E : 0x20);
    func_8008CD40(0xFA, 0x5A);
    func_8008CCDC(D_801377B0, D_800E55A0 ? D_801377B4 : D_801377C0);
    func_8008CD40(100, 0x69);
    func_8008CCDC(D_801377CC, D_80137834_optionRow == 1 ? 0x3E : 0x20);
    func_8008CD40(0xFA, 0x69);
    if (D_800EC410.unk8142 == 0) {
        func_8008CCDC(D_801377DC);
    } else {
        func_8008CCDC(D_801377E0);
    }
    func_8008CD40(100, 0x78);
    func_8008CCDC(D_801377E4, D_80137834_optionRow == 2 ? 0x3E : 0x20);
    func_8008CD40(0xFA, 0x78);
    if (D_800EC410.unk8140) {
        func_8008CCDC(D_801377E0);
    } else {
        func_8008CCDC(D_801377DC);
    }
    func_8008CD40(100, 0x87);
    func_8008CCDC(D_801377F4, D_80137834_optionRow == 3 ? 0x3E : 0x20);
    func_8008CD40(0xFA, 0x87);
    func_8008CD40(100, 0x96);
    func_8008CCDC(D_80137808, D_80137834_optionRow == 4 ? 0x3E : 0x20);
    func_8008CD40(0xFA, 0x96);
    if (D_800EC410.unk8141) {
        func_8008CCDC(D_801377E0);
    } else {
        func_8008CCDC(D_801377DC);
    }
    func_8005EF58();
    func_8005ECCC();
    return 0;
}
