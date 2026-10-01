#include "ctx.h"
#include "pad.h"
#include "game.h"



extern Pad D_800E53E0_pad;
extern Game D_800EC410_game;
extern s32 D_80137830_subState;
extern s32 D_80137834_optionRow;
extern s32 D_800E55A0_padActionStickMode;
extern char D_80137778_strVibPow[];
extern char D_80137788_strOptionMenu[];
extern char D_801377A0_strActionStick[];
extern char D_801377B0_strFmtS[];
extern char D_801377B4_strSubjective[];
extern char D_801377C0_strObjective[];
extern char D_801377CC_strStereoType[];
extern char D_801377DC_strOff[];
extern char D_801377E0_strOn[];
extern char D_801377E4_strVibration[];
extern char D_801377F4_strVibrationTest[];
extern char D_80137808_strRemoteVib[];

extern void Sound_PlaySE_800878D0(s32);
extern void Sound_SetStereo_80087D3C(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void DebugText_SetPosForced_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(char *, ...);
extern void Pad_DebugSticks_8005EF58(void);
extern void Pad_DebugGraph_8005ECCC(void);

#define PRESSED(m) ((D_800E53E0_pad.changed & D_800E53E0_pad.held) & (m))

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
            if (D_800E53E0_pad.actionStickMode == 0) {
                D_800E53E0_pad.actionStickMode = 1;
            } else {
                D_800E53E0_pad.actionStickMode = 0;
            }
        }
        break;
    case 1:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.stereo ^= 1;
            Sound_SetStereo_80087D3C(D_800EC410_game.stereo);
        }
        break;
    case 2:
        if (PRESSED(0x8000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.vibration = !D_800EC410_game.vibration;
        }
        if (PRESSED(0x2000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.vibration = !D_800EC410_game.vibration;
        }
        break;
    case 3:
        if (D_800E53E0_pad.samples[D_800E53E0_pad.head].b[3] >= 0x29) {
            Pad_Vibrate_8001418C(0, 1, 2);
        }
        if (D_800EC410_game.vibration != 0) {
            s = D_800E53E0_pad.samples[D_800E53E0_pad.head].b[1];
            if (s >= 11) {
                Pad_Vibrate_8001418C(1, s * 2, 2);
                DebugText_SetPosForced_8008CD40(200, 200);
                DebugText_PrintfForced_8008CCDC(D_80137778_strVibPow, s * 2);
            }
        }
        break;
    case 4:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.remoteVib ^= 1;
        }
        break;
    }
    DebugText_SetPosForced_8008CD40(100, 0x3C);
    DebugText_PrintfForced_8008CCDC(D_80137788_strOptionMenu);
    DebugText_SetPosForced_8008CD40(100, 0x5A);
    DebugText_PrintfForced_8008CCDC(D_801377A0_strActionStick, D_80137834_optionRow == 0 ? 0x3E : 0x20);
    DebugText_SetPosForced_8008CD40(0xFA, 0x5A);
    DebugText_PrintfForced_8008CCDC(D_801377B0_strFmtS, D_800E55A0_padActionStickMode ? D_801377B4_strSubjective : D_801377C0_strObjective);
    DebugText_SetPosForced_8008CD40(100, 0x69);
    DebugText_PrintfForced_8008CCDC(D_801377CC_strStereoType, D_80137834_optionRow == 1 ? 0x3E : 0x20);
    DebugText_SetPosForced_8008CD40(0xFA, 0x69);
    if (D_800EC410_game.stereo == 0) {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    }
    DebugText_SetPosForced_8008CD40(100, 0x78);
    DebugText_PrintfForced_8008CCDC(D_801377E4_strVibration, D_80137834_optionRow == 2 ? 0x3E : 0x20);
    DebugText_SetPosForced_8008CD40(0xFA, 0x78);
    if (D_800EC410_game.vibration) {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    }
    DebugText_SetPosForced_8008CD40(100, 0x87);
    DebugText_PrintfForced_8008CCDC(D_801377F4_strVibrationTest, D_80137834_optionRow == 3 ? 0x3E : 0x20);
    DebugText_SetPosForced_8008CD40(0xFA, 0x87);
    DebugText_SetPosForced_8008CD40(100, 0x96);
    DebugText_PrintfForced_8008CCDC(D_80137808_strRemoteVib, D_80137834_optionRow == 4 ? 0x3E : 0x20);
    DebugText_SetPosForced_8008CD40(0xFA, 0x96);
    if (D_800EC410_game.remoteVib) {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    }
    Pad_DebugSticks_8005EF58();
    Pad_DebugGraph_8005ECCC();
    return 0;
}
