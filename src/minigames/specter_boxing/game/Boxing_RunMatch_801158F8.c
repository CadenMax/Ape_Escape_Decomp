#include "ctx.h"
#include "boxer.h"

typedef struct Txt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 roundChar;                      // round number character (round + "1")
    s16 unkA;
    s16 secTensChar;                    // clock seconds tens character
    s16 secOnesChar;                    // clock seconds ones character
} Txt;

extern s16 D_800BCE04_gameFlags;
extern s16 D_800BCF46_notPaused;
extern s16 D_800BCF30_menuCursor;
extern s16 D_800BCF32_menuTimer;
extern u8 *D_800BCE4C_hudOt;
extern s16 D_800BCE16_sceneTimer;
extern s32 D_800BCE88_padPressed;
extern s16 D_800BCDFC_frameCount;
extern s32 D_800BCE1C_padHeld;
extern s16 D_800BCF1A_round;
extern s16 D_800BCF18_clockSeconds;
extern s16 D_800BCF40_secondFrames;
extern s16 D_800BCE98_roundScores[4];
extern s16 D_800BCE84_matchResult;
extern s16 D_800BCF2E_championKOs;
extern s16 D_800BCF42_ladderPlace;
extern void (*D_800BCF14_frameFunc)(void);
extern u16 D_80135DC4 __attribute__((section(".data")));
extern Boxer D_80146380_boxers[];
extern u16 D_8012EEE0_introAnimScript[];
extern u16 func_8012EF08[];
extern Txt D_8012EEC0_roundClockText;
extern u16 D_8012EF4C[];
extern u16 D_8012EF68[];
extern u16 D_8012EF84[];
extern u16 D_8012EF2C_decisionWinScript[];
extern u16 D_8012EFA0_koWinScript[];
extern u16 D_8012EFB0[];
extern u16 D_8012EFC0[];
extern u16 D_8012EFD0[];
extern Txt D_8012F0B4_winnerText;
extern Txt func_8012F0C8;

extern void Boxing_FadeOutBgm_801121B4(s32);
extern void Boxing_ResetBoxerAnims_8010A254(void);
extern u16 Boxing_Rand_80111D38(void);
extern void Boxing_StartAnimScript_8010A3CC(Boxer *, u16 *);
extern void Boxing_ResetCameraSweep_80110388(void);
extern void Boxing_DrawNameplate_80103F14(void *, s32, s32, s32);
extern void Boxing_ScriptedSplitFrame_80114CA4(void);
extern void Boxing_ResultFrame_80114E44(void);
extern void Boxing_ResetBoxerPositions_8010A298(void);
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern void Boxing_DrawSprite_80101F00(u8 *, s32, s32, s32);
extern void Boxing_SplitViewFrame_80114B30(void);
extern s16 Boxing_PauseMenu_80115728();
extern void Boxing_ShowBanner_80104A04(s32, s32);
extern void Boxing_ResetRound_8010A19C(void);
extern s16 Boxing_FightFrame_8011493C(void);
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_PrintText_80104BA4(Txt *);
extern void func_8010A22C(void);
extern void Boxing_RefillHealth_8010A234(void);
extern s32 Boxing_NameplateWidth_80104D10(s32);
extern void Boxing_StartCameraOrbit_80110364(s32);

s16 Boxing_RunMatch_801158F8(void) {
    s16 i;
    s16 ret;
    s16 k;
    s16 v;
    s16 cnt;
    s16 x;
    u16 r;
    s16 d;
    u16 *p;
    Txt *t;
    void (*fn)(void);
    s16 f;
    s32 m;

    Boxing_FadeOutBgm_801121B4(0x32);
    D_800BCF46_notPaused = 1;
    D_800BCF30_menuCursor = 0;
    D_800BCF32_menuTimer = 0;
    D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0x10FF) | 0x500;
    i = 0;
    Boxing_ResetBoxerAnims_8010A254();
    r = Boxing_Rand_80111D38() & 0x1FF;
    d = r - 0x100;
    k = d & 1;
    D_8012EEE0_introAnimScript[4] = r + 0x700;
    func_8012EF08[4] = 0x800 - d;
    Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], D_8012EEE0_introAnimScript);
    k ^= 1;
    Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], func_8012EF08);
    D_800BCE16_sceneTimer = 0;
    Boxing_ResetCameraSweep_80110388();
    do {
        Boxing_DrawNameplate_80103F14(D_800BCE4C_hudOt + 0x38, 0x14, 0x48, D_80146380_boxers[0].id);
        Boxing_DrawNameplate_80103F14(D_800BCE4C_hudOt + 0x38, 0x94, 0x94, D_80146380_boxers[1].id);
        Boxing_DrawNameplate_80103F14(D_800BCE4C_hudOt + 0x38, 0x8C, 0x6C, 0x14);
        Boxing_ScriptedSplitFrame_80114CA4();
        if (D_800BCE88_padPressed & 0x860) {
            break;
        }
    } while (++i < 0x190);
    Boxing_ResetBoxerPositions_8010A298();
    D_800BCDFC_frameCount = 0;
    D_800BCE1C_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    Boxing_PlayBgm_8011187C(0);
    t = &D_8012EEC0_roundClockText;
    D_800BCF1A_round = 0;
    do {
        D_800BCF46_notPaused = 1;
        D_800BCF30_menuCursor = 0;
        D_800BCF32_menuTimer = 0;
        if (D_800BCF1A_round != 0) {
            D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0x10FF) | 0x300;
            i = 0;
            Boxing_ResetBoxerAnims_8010A254();
            D_800BCE16_sceneTimer = 0;
            Boxing_ResetCameraSweep_80110388();
            do {
                if (i < 0xC8) {
                    Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt + 0x34, 0x80A0, 0x8080, 0xB);
                }
                Boxing_SplitViewFrame_80114B30();
                if ((ret = Boxing_PauseMenu_80115728()) != 0) {
                    break;
                }
                if (D_800BCF46_notPaused != 0) {
                    i++;
                }
            } while (i < 0x1F4);
            if (ret != 0) {
                goto end;
            }
        }
        D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0x10FF) | 0x600;
        Boxing_ShowBanner_80104A04(D_800BCF1A_round + 1, 0x5A);
        i = 0;
        Boxing_ResetRound_8010A19C();
        D_800BCE16_sceneTimer = 0;
        do {
            Boxing_FightFrame_8011493C();
            ret = Boxing_PauseMenu_80115728();
            if (ret != 0) {
                break;
            }
            if (D_800BCF46_notPaused != 0) {
                if (i == 0x5C) {
                    Boxing_ShowBanner_80104A04(0, 0x25);
                }
                i++;
                // empty do/while (0): moves the not-paused branch target onto the loop test; needed for the byte match
                do {} while (0);
            }
        } while (i < 100);
        if (ret != 0) {
            goto end;
        }
        Boxing_PlaySE_80112038(0xD);
        D_800BCF18_clockSeconds = 0;
        D_800BCF40_secondFrames = 0x32;
        D_800BCE16_sceneTimer = 0;
        D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0x10FF) | 0x200;
        for (;;) {
            if (Boxing_FightFrame_8011493C() == 0) {
                ret = Boxing_PauseMenu_80115728(D_800BCF46_notPaused);
                if (ret != 0) {
                    break;
                }
                t->roundChar = D_800BCF1A_round + '1';
                t->secTensChar = D_800BCF18_clockSeconds / 10 + '0';
                t->secOnesChar = D_800BCF18_clockSeconds % 10 + '0';
                Boxing_PrintText_80104BA4(t);
                if (D_800BCF46_notPaused != 0) {
                    if (D_800BCF40_secondFrames != 0) {
                        D_800BCF40_secondFrames--;
                    } else {
                        D_800BCF40_secondFrames = 0x32;
                        if (++D_800BCF18_clockSeconds >= 60) {
                            break;
                        }
                    }
                }
                if (!(D_800BCE04_gameFlags & 0xC000)) {
                    continue;
                }
            }
            break;
        }
        if (D_800BCE04_gameFlags & 0xC000) {
            break;
        }
        m = D_800BCF18_clockSeconds * 3 + D_800BCF40_secondFrames; m = D_800BCF30_menuCursor * 5 + D_800BCF32_menuTimer; m = D_800BCE16_sceneTimer * 7 + D_800BCF2E_championKOs; m = D_800BCF42_ladderPlace * 9 + D_800BCE84_matchResult; m = D_800BCF46_notPaused * 11 + D_800BCF1A_round; m = D_800BCE04_gameFlags * 13 + D_800BCF30_menuCursor; m = D_800BCF32_menuTimer * 15 + D_800BCF18_clockSeconds; m = D_800BCF40_secondFrames * 17 + D_800BCF2E_championKOs;
        i = 0;
        D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0x10FF) | 0x600;
        D_800BCE98_roundScores[D_800BCF1A_round] = D_80135DC4;
        func_8010A22C();
        do {
            Boxing_FightFrame_8011493C();
            ret = Boxing_PauseMenu_80115728();
            if (ret != 0) {
                break;
            }
            if (D_800BCF46_notPaused != 0) {
                if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
                    Boxing_PlaySE_80112038(0xD);
                }
                i++;
                // empty do/while (0): moves the not-paused branch target onto the loop test; needed for the byte match
                do {} while (0);
            }
        } while (i < 100);
        if (ret != 0) {
            goto end;
        }
    } while (++D_800BCF1A_round < 3);
    if (ret != 0) {
        goto end;
    }
    Boxing_RefillHealth_8010A234();
    if (D_800BCF1A_round >= 3) {
        cnt = 0;
        for (k = 0; k < 3; k++) {
            if (D_800BCE98_roundScores[k] > 0) {
                cnt++;
            }
            if (D_800BCE98_roundScores[k] < 0) {
                cnt--;
            }
        }
        D_800BCE04_gameFlags |= 0xC000;
        if (cnt > 0) {
            D_800BCE04_gameFlags &= 0xBFFF;
        }
        if (cnt < 0) {
            D_800BCE04_gameFlags &= 0x7FFF;
        }
        i = cnt;
        D_800BCF1A_round = 4;
        D_800BCF18_clockSeconds = 0;
        D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0xD0FF) | 0xC00;
        for (k = 0; k < 2; k++) {
            if (D_800BCE04_gameFlags & (0x4000 << k)) {
                if (i == -1 || i == 1) {
                    p = D_8012EF4C;
                } else if ((k ^ cnt) & 1) {
                    p = D_8012EF68;
                } else {
                    p = D_8012EF84;
                }
            } else {
                p = D_8012EF2C_decisionWinScript;
            }
            Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], p);
        }
        switch (D_800BCE04_gameFlags & 0xC000) {
        case 0x8000:
            D_800BCE84_matchResult = 0;
            break;
        case 0x4000:
            D_800BCE84_matchResult = 1;
            break;
        default:
            D_800BCE84_matchResult = 2;
            break;
        }
        Boxing_FadeOutBgm_801121B4(0xC8);
        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[D_800BCE84_matchResult & 1].id) / 2;
        D_800BCE16_sceneTimer = 0;
        Boxing_ResetCameraSweep_80110388();
        do {
            if (i < 0x57) {
                Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt + 0x38, 0x80A0, 0x8080, 0x1B);
            }
            if (i >= 0x64) {
                if (D_800BCE84_matchResult < 2) {
                    Boxing_PrintText_80104BA4(&D_8012F0B4_winnerText);
                    Boxing_DrawNameplate_80103F14(D_800BCE4C_hudOt + 0x38, x, 0x68, D_80146380_boxers[D_800BCE84_matchResult].id);
                } else {
                    Boxing_PrintText_80104BA4(&func_8012F0C8);
                }
            }
            Boxing_ScriptedSplitFrame_80114CA4();
            if (i >= 0x96 && (D_800BCE88_padPressed & 0x860)) {
                break;
            }
        } while (++i < 0x1F4);
        D_800BCF14_frameFunc = Boxing_ScriptedSplitFrame_80114CA4;
    } else {
        Txt *t2;
        t2 = &D_8012EEC0_roundClockText;
        D_800BCF2E_championKOs++;
        i = 0;
        D_800BCE16_sceneTimer = 0;
        D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0xD0FF) | 0x800;
    lp2:
        if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
            Boxing_PlaySE_80112038(0xD);
        }
        Boxing_FightFrame_8011493C();
        t2->roundChar = D_800BCF1A_round + '1';
        t2->secTensChar = D_800BCF18_clockSeconds / 10 + '0';
        t2->secOnesChar = D_800BCF18_clockSeconds % 10 + '0';
        Boxing_PrintText_80104BA4(t2);
        if (i > 0x28 && i < 0x64 && ((D_80146380_boxers[0].flags | D_80146380_boxers[1].flags) & 0x20)) {
            i = 0x64;
            // empty do/while (0): lets the branch delay slot take the ++i from the loop tail; needed for the byte match
            do {} while (0);
        }
        if (++i < 0xC8) goto lp2;
        Boxing_FadeOutBgm_801121B4(0x96);
        for (k = 0; k < 2; k++) {
            f = D_800BCE04_gameFlags;
            if (!(f & (0x4000 << k))) {
                p = D_8012EFA0_koWinScript;
                m = D_80146380_boxers[k].gloveGapLevel;
                if (m != 0) {
                    p = D_8012EFB0;
                }
                if (m >= 0x21) {
                    p = D_8012EFC0;
                }
                if (!(f & 0x1000) && k == 0 && D_800BCF42_ladderPlace < 2) {
                    p = D_8012EFD0;
                }
                Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], p);
            }
        }
        Boxing_StartCameraOrbit_80110364(0x80);
        switch (D_800BCE04_gameFlags & 0xC000) {
        case 0x8000:
            D_800BCE84_matchResult = 0;
            break;
        case 0x4000:
            D_800BCE84_matchResult = 1;
            break;
        default:
            D_800BCE84_matchResult = 2;
            break;
        }
        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[D_800BCE84_matchResult & 1].id) / 2;
        do {
            if (D_800BCE84_matchResult < 2) {
                Boxing_PrintText_80104BA4(&D_8012F0B4_winnerText);
                Boxing_DrawNameplate_80103F14(D_800BCE4C_hudOt + 0x38, x, 0x68, D_80146380_boxers[D_800BCE84_matchResult].id);
            } else {
                Boxing_PrintText_80104BA4(&func_8012F0C8);
            }
            Boxing_ResultFrame_80114E44();
            if (D_800BCE88_padPressed & 0x860) {
                break;
            }
        } while (++i < 0x1F4);
        D_800BCF14_frameFunc = Boxing_ResultFrame_80114E44;
    }
    if (!(D_800BCE04_gameFlags & 0x1000) && D_800BCE84_matchResult > 0) {
        for (i = 0; i < 0x1F4; i++) {
            if (i >= 0x64) {
                Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt + 0x34, 0x80A0, 0x8080, 0x12);
            }
            D_800BCF14_frameFunc();
            if (i >= 0xC8 && (D_800BCE88_padPressed & 0x800)) {
                break;
            }
        }
    }
    switch (D_800BCE04_gameFlags & 0xC000) {
    case 0x8000:
        D_800BCE84_matchResult = 0;
        break;
    case 0x4000:
        D_800BCE84_matchResult = 1;
        break;
    default:
        D_800BCE84_matchResult = 2;
        break;
    }
    return ret;
end:
    return ret;
}
