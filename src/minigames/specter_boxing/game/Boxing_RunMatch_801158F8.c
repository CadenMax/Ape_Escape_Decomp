#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

extern s16 D_80135D08_gameFlags;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern u32 *D_80135D50_hudOt;
extern s16 D_80135D1A_sceneTimer;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135D00_frameCount;
extern s32 D_80135D20_padHeld;
extern s16 D_80135E1E_round;
extern s16 D_80135E1C_clockSeconds;
extern s16 D_80135E44_secondFrames;
extern s16 D_80135D9C_roundScores[4];
extern s16 D_80135D88_matchResult;
extern s16 D_80135E32_championKOs;
extern s16 D_80135E46_ladderPlace;
extern void (*D_80135E18_frameFunc)(void);
extern u16 D_80135DC4_scoreBalance __attribute__((section(".data")));
extern Boxer D_80146380_boxers[];
extern u16 D_8012EEE0_introAnimScript[];
extern u16 func_8012EF08[];
// Text strings for Boxing_DrawText_80102150: 0xFF00 (position), x, y, then one halfword per character, 0xFFFF ends it.
// D_8012EEC0_roundClockText is "R" + [4] the round digit + " " + [6] [7] the clock seconds.
extern u16 D_8012EEC0_roundClockText[];
extern u16 D_8012EF4C_decisionLossCloseScript[];
extern u16 D_8012EF68_decisionLossScriptA[];
extern u16 D_8012EF84_decisionLossScriptB[];
extern u16 D_8012EF2C_decisionWinScript[];
extern u16 D_8012EFA0_koWinScript[];
extern u16 D_8012EFB0_koWinAltHeadScript[]; // koWinScript's moves (anims 11, 12) with altHeadIndex 1 (command 0x8001); the KO winner's script when its gloveGapLevel is 1..0x20
extern u16 D_8012EFC0_koWinCrouchScript[];
extern u16 D_8012EFD0_koWinJumpScript[];
extern u16 D_8012F0B4_winnerText[];
extern u16 func_8012F0C8[];

extern void Boxing_FadeOutBgm_801121B4(s16 frames);
extern void Boxing_ResetBoxerAnims_8010A254(void);
extern void Boxing_ResetCameraSweep_80110388(void);
extern void Boxing_DrawNameplate_80103F14(void *ot, s16 x, s16 y, s16 line);
extern void Boxing_ResetBoxerPositions_8010A298(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void Boxing_PlayBgm_8011187C(s16 idx);
extern s32 Boxing_SplitViewFrame_80114B30(void);
extern void Boxing_ResetRound_8010A19C(void);
extern s16 Boxing_PlaySE_80112038(s16 idx);
extern void Boxing_EmptyStub_8010A22C(void);
extern void Boxing_RefillHealth_8010A234(void);
extern s32 Boxing_NameplateWidth_80104D10(s16 n);
extern void Boxing_StartCameraOrbit_80110364(s16 pitch);

// takes no parameter; Boxing_RunGame passes one, which is ignored
s16 Boxing_RunMatch_801158F8(void) {
    s16 i;
    s16 ret;
    s16 k;
    s16 cnt;
    s16 x;
    u16 r;
    s16 d;
    u16 *p;
    u16 *t;
    void (*fn)(void);
    s16 f;
    s32 m;

    Boxing_FadeOutBgm_801121B4(0x32);
    D_80135E4A_notPaused = 1;
    D_80135E34_menuCursor = 0;
    D_80135E36_menuTimer = 0;
    D_80135D08_gameFlags = (D_80135D08_gameFlags & 0x10FF) | 0x500;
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
    D_80135D1A_sceneTimer = 0;
    Boxing_ResetCameraSweep_80110388();

    do {
        Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, 0x14, 0x48, D_80146380_boxers[0].id);
        Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, 0x94, 0x94, D_80146380_boxers[1].id);
        Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, 0x8C, 0x6C, 0x14);
        Boxing_ScriptedSplitFrame_80114CA4();

        if (D_80135D8C_padPressed & 0x860) {
            break;
        }
    } while (++i < 0x190);

    Boxing_ResetBoxerPositions_8010A298();
    D_80135D00_frameCount = 0;
    D_80135D20_padHeld = -1;
    DrawSync(0);
    VSync(0);
    Boxing_PlayBgm_8011187C(0);
    t = D_8012EEC0_roundClockText;
    D_80135E1E_round = 0;
    do {
        D_80135E4A_notPaused = 1;
        D_80135E34_menuCursor = 0;
        D_80135E36_menuTimer = 0;

        if (D_80135E1E_round != 0) {
            D_80135D08_gameFlags = (D_80135D08_gameFlags & 0x10FF) | 0x300;
            i = 0;
            Boxing_ResetBoxerAnims_8010A254();
            D_80135D1A_sceneTimer = 0;
            Boxing_ResetCameraSweep_80110388();

            do {
                if (i < 0xC8) {
                    // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                    ((void (*)(s32, s32, s32, s32))Boxing_DrawSprite_80101F00)((s32)(D_80135D50_hudOt + 0xD), 0x80A0, 0x8080, 0xB);
                }

                Boxing_SplitViewFrame_80114B30();

                // Called through a cast where the bytes need it: an unprototyped call (no argument conversions); it reads the s32 return value as s16.
                if ((ret = ((s16 (*)())Boxing_PauseMenu_80115728)()) != 0) {
                    break;
                }

                if (D_80135E4A_notPaused != 0) {
                    i++;
                }
            } while (i < 0x1F4);

            if (ret != 0) {
                break;
            }
        }

        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0x10FF) | 0x600;
        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
        ((void (*)(s32, s32))Boxing_ShowBanner_80104A04)(D_80135E1E_round + 1, 0x5A);
        i = 0;
        Boxing_ResetRound_8010A19C();
        D_80135D1A_sceneTimer = 0;

        do {
            Boxing_FightFrame_8011493C();
            // Called through a cast where the bytes need it: an unprototyped call (no argument conversions); it reads the s32 return value as s16.
            ret = ((s16 (*)())Boxing_PauseMenu_80115728)();
            if (ret != 0) {
                break;
            }

            if (D_80135E4A_notPaused != 0) {
                if (i == 0x5C) {
                    Boxing_ShowBanner_80104A04(0, 0x25);
                }

                i++;
                // empty do/while (0): moves the not-paused branch target onto the loop test; needed for the byte match
                do {} while (0);
            }
        } while (i < 100);

        if (ret != 0) {
            break;
        }

        Boxing_PlaySE_80112038(0xD);
        D_80135E1C_clockSeconds = 0;
        D_80135E44_secondFrames = 0x32;
        D_80135D1A_sceneTimer = 0;
        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0x10FF) | 0x200;

        for (;;) {
            // Called through a cast where the bytes need it: it reads the s32 return value as s16.
            if (((s16 (*)(void))Boxing_FightFrame_8011493C)() == 0) {
                // Called through a cast where the bytes need it: an unprototyped call (no argument conversions); it reads the s32 return value as s16.
                ret = ((s16 (*)())Boxing_PauseMenu_80115728)(D_80135E4A_notPaused);
                if (ret != 0) {
                    break;
                }

                t[4] = D_80135E1E_round + '1';
                t[6] = D_80135E1C_clockSeconds / 10 + '0';
                t[7] = D_80135E1C_clockSeconds % 10 + '0';
                Boxing_PrintText_80104BA4(t);

                if (D_80135E4A_notPaused != 0) {
                    if (D_80135E44_secondFrames != 0) {
                        D_80135E44_secondFrames--;
                    } else {
                        D_80135E44_secondFrames = 0x32;

                        if (++D_80135E1C_clockSeconds >= 60) {
                            break;
                        }
                    }
                }

                if (!(D_80135D08_gameFlags & 0xC000)) {
                    continue;
                }
            }
            break;
        }

        if (D_80135D08_gameFlags & 0xC000) {
            break;
        }

        // eight dead stores to m: none is read, but all eight are needed for the byte match
        // (fewer changes register allocation in the rest of the function)
        m = D_80135E1C_clockSeconds * 3 + D_80135E44_secondFrames; m = D_80135E34_menuCursor * 5 + D_80135E36_menuTimer; m = D_80135D1A_sceneTimer * 7 + D_80135E32_championKOs; m = D_80135E46_ladderPlace * 9 + D_80135D88_matchResult; m = D_80135E4A_notPaused * 11 + D_80135E1E_round; m = D_80135D08_gameFlags * 13 + D_80135E34_menuCursor; m = D_80135E36_menuTimer * 15 + D_80135E1C_clockSeconds; m = D_80135E44_secondFrames * 17 + D_80135E32_championKOs;
        i = 0;
        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0x10FF) | 0x600;
        D_80135D9C_roundScores[D_80135E1E_round] = D_80135DC4_scoreBalance;
        Boxing_EmptyStub_8010A22C();

        do {
            Boxing_FightFrame_8011493C();
            // Called through a cast where the bytes need it: an unprototyped call (no argument conversions); it reads the s32 return value as s16.
            ret = ((s16 (*)())Boxing_PauseMenu_80115728)();
            if (ret != 0) {
                break;
            }

            if (D_80135E4A_notPaused != 0) {
                if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
                    Boxing_PlaySE_80112038(0xD);
                }

                i++;
                // empty do/while (0): moves the not-paused branch target onto the loop test; needed for the byte match
                do {} while (0);
            }
        } while (i < 100);

        if (ret != 0) {
            break;
        }
    } while (++D_80135E1E_round < 3);

    if (ret != 0) {
        return ret;
    }

    Boxing_RefillHealth_8010A234();

    if (D_80135E1E_round >= 3) {
        cnt = 0;

        for (k = 0; k < 3; k++) {
            if (D_80135D9C_roundScores[k] > 0) {
                cnt++;
            }

            if (D_80135D9C_roundScores[k] < 0) {
                cnt--;
            }
        }

        D_80135D08_gameFlags |= 0xC000;

        if (cnt > 0) {
            D_80135D08_gameFlags &= 0xBFFF;
        }

        if (cnt < 0) {
            D_80135D08_gameFlags &= 0x7FFF;
        }

        i = cnt;
        D_80135E1E_round = 4;
        D_80135E1C_clockSeconds = 0;
        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xD0FF) | 0xC00;

        for (k = 0; k < 2; k++) {
            if (D_80135D08_gameFlags & (0x4000 << k)) {
                if (i == -1 || i == 1) {
                    p = D_8012EF4C_decisionLossCloseScript;
                } else if ((k ^ cnt) & 1) {
                    p = D_8012EF68_decisionLossScriptA;
                } else {
                    p = D_8012EF84_decisionLossScriptB;
                }
            } else {
                p = D_8012EF2C_decisionWinScript;
            }

            Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], p);
        }

        switch (D_80135D08_gameFlags & 0xC000) {
        case 0x8000:
            D_80135D88_matchResult = 0;
            break;
        case 0x4000:
            D_80135D88_matchResult = 1;
            break;
        default:
            D_80135D88_matchResult = 2;
            break;
        }

        Boxing_FadeOutBgm_801121B4(0xC8);
        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[D_80135D88_matchResult & 1].id) / 2;
        D_80135D1A_sceneTimer = 0;
        Boxing_ResetCameraSweep_80110388();

        do {
            if (i < 0x57) {
                // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                ((void (*)(s32, s32, s32, s32))Boxing_DrawSprite_80101F00)((s32)(D_80135D50_hudOt + 0xE), 0x80A0, 0x8080, 0x1B);
            }

            if (i >= 0x64) {
                if (D_80135D88_matchResult < 2) {
                    Boxing_PrintText_80104BA4(D_8012F0B4_winnerText);
                    Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, x, 0x68, D_80146380_boxers[D_80135D88_matchResult].id);
                } else {
                    Boxing_PrintText_80104BA4(func_8012F0C8);
                }
            }

            Boxing_ScriptedSplitFrame_80114CA4();

            if (i >= 0x96 && (D_80135D8C_padPressed & 0x860)) {
                break;
            }
        } while (++i < 0x1F4);

        D_80135E18_frameFunc = (void (*)(void))Boxing_ScriptedSplitFrame_80114CA4;
    } else {
        u16 *text;
        text = D_8012EEC0_roundClockText;
        D_80135E32_championKOs++;
        i = 0;
        D_80135D1A_sceneTimer = 0;
        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xD0FF) | 0x800;
    lp2:
        if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
            Boxing_PlaySE_80112038(0xD);
        }

        Boxing_FightFrame_8011493C();
        text[4] = D_80135E1E_round + '1';
        text[6] = D_80135E1C_clockSeconds / 10 + '0';
        text[7] = D_80135E1C_clockSeconds % 10 + '0';
        Boxing_PrintText_80104BA4(text);

        if (i > 0x28 && i < 0x64 && ((D_80146380_boxers[0].flags | D_80146380_boxers[1].flags) & 0x20)) {
            i = 0x64;
            // empty do/while (0): lets the branch delay slot take the ++i from the loop tail; needed for the byte match
            do {} while (0);
        }

        // goto rather than a do/while: a real loop's notes change the allocation; needed for the byte match
        if (++i < 0xC8) goto lp2;
        Boxing_FadeOutBgm_801121B4(0x96);

        for (k = 0; k < 2; k++) {
            f = D_80135D08_gameFlags;
            if (!(f & (0x4000 << k))) {
                p = D_8012EFA0_koWinScript;
                m = D_80146380_boxers[k].gloveGapLevel;
                if (m != 0) {
                    p = D_8012EFB0_koWinAltHeadScript;
                }

                if (m >= 0x21) {
                    p = D_8012EFC0_koWinCrouchScript;
                }

                if (!(f & 0x1000) && k == 0 && D_80135E46_ladderPlace < 2) {
                    p = D_8012EFD0_koWinJumpScript;
                }

                Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[k], p);
            }
        }

        Boxing_StartCameraOrbit_80110364(0x80);

        switch (D_80135D08_gameFlags & 0xC000) {
        case 0x8000:
            D_80135D88_matchResult = 0;
            break;
        case 0x4000:
            D_80135D88_matchResult = 1;
            break;
        default:
            D_80135D88_matchResult = 2;
            break;
        }

        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[D_80135D88_matchResult & 1].id) / 2;
        do {
            if (D_80135D88_matchResult < 2) {
                Boxing_PrintText_80104BA4(D_8012F0B4_winnerText);
                Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, x, 0x68, D_80146380_boxers[D_80135D88_matchResult].id);
            } else {
                Boxing_PrintText_80104BA4(func_8012F0C8);
            }

            Boxing_ResultFrame_80114E44();

            if (D_80135D8C_padPressed & 0x860) {
                break;
            }
        } while (++i < 0x1F4);

        D_80135E18_frameFunc = (void (*)(void))Boxing_ResultFrame_80114E44;
    }

    if (!(D_80135D08_gameFlags & 0x1000) && D_80135D88_matchResult > 0) {
        for (i = 0; i < 0x1F4; i++) {
            if (i >= 0x64) {
                // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                ((void (*)(s32, s32, s32, s32))Boxing_DrawSprite_80101F00)((s32)(D_80135D50_hudOt + 0xD), 0x80A0, 0x8080, 0x12);
            }

            D_80135E18_frameFunc();

            if (i >= 0xC8 && (D_80135D8C_padPressed & 0x800)) {
                break;
            }
        }
    }

    switch (D_80135D08_gameFlags & 0xC000) {
    case 0x8000:
        D_80135D88_matchResult = 0;
        break;
    case 0x4000:
        D_80135D88_matchResult = 1;
        break;
    default:
        D_80135D88_matchResult = 2;
        break;
    }

    return ret;
}
