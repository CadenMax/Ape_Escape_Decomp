#include "ctx.h"

typedef struct Txt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 secTensChar;                    // tens digit character of the training clock
    s16 secOnesChar;                    // ones digit character
} Txt;

extern s16 D_80135D00_frameCount;
extern s32 D_80135D20_padHeld;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern s16 D_80135D08_gameFlags;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135E1C_clockSeconds;
extern s16 D_80135E44_secondFrames;
extern Txt D_8012EED4_trainingTimeText;

extern void Boxing_FadeOutBgm_801121B4(s16 frames);
extern void DrawSync(s32);
extern void VSync(s32);
extern void Boxing_PlayBgm_8011187C(s16 idx);
extern void Boxing_ResetRound_8010A19C(void);
extern s16 Boxing_FightFrame_8011493C(void);
extern s16 Boxing_PauseMenu_80115728();
extern void Boxing_ShowBanner_80104A04(s16 idx, s16 val);
extern s16 Boxing_PlaySE_80112038(s16 idx);
extern void Boxing_PrintText_80104BA4(Txt *);
extern void Boxing_EmptyStub_8010A22C(void);

s16 Boxing_RunTraining_80116D74(void) {
    s16 i;
    s16 ret;
    s16 v;

    Boxing_FadeOutBgm_801121B4(0x32);
    D_80135D00_frameCount = 0;
    D_80135D20_padHeld = -1;
    DrawSync(0);
    VSync(0);
    D_80135E4A_notPaused = 1;
    D_80135E34_menuCursor = 0;
    D_80135E36_menuTimer = 0;
    Boxing_PlayBgm_8011187C(0);
    i = 0;
    D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xFF) | 0x600;
    Boxing_ResetRound_8010A19C();
    D_80135D1A_sceneTimer = 0;

    while (i < 100) {
        Boxing_FightFrame_8011493C();
        ret = Boxing_PauseMenu_80115728();
        if (ret != 0) {
            break;
        }

        if (D_80135E4A_notPaused != 0) {
            if (i == 0x5C) {
                Boxing_ShowBanner_80104A04(0, 0x25);
            }

            i++;
        }
    }

    if (ret == 0) {
        Boxing_PlaySE_80112038(0xD);
        D_80135E1C_clockSeconds = 0;
        D_80135E44_secondFrames = 0x32;
        D_80135D1A_sceneTimer = 0;
        D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xFF) | 0x200;

        for (;;) {
            if (Boxing_FightFrame_8011493C() == 0) {
                ret = Boxing_PauseMenu_80115728(D_80135E4A_notPaused);
                if (ret != 0) {
                    break;
                }

                v = D_80135E1C_clockSeconds;
                D_8012EED4_trainingTimeText.secTensChar = v / 10 + '0';
                D_8012EED4_trainingTimeText.secOnesChar = v % 10 + '0';
                Boxing_PrintText_80104BA4(&D_8012EED4_trainingTimeText);

                if (D_80135E4A_notPaused != 0) {
                    if (D_80135E44_secondFrames != 0) {
                        D_80135E44_secondFrames--;
                    } else {
                        D_80135E44_secondFrames = 0x32;

                        if (++D_80135E1C_clockSeconds >= 60) {
                            // jump to the in-loop finish; break + a test after the loop adds a
                            // branch on the pause-menu exit -- needed for the byte match
                            goto fin;
                        }
                    }
                }

                if (!(D_80135D08_gameFlags & 0xC000)) {
                    continue;
                }
            }

        fin:
            if (ret == 0) {
                D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xFF) | 0x600;
                Boxing_PlaySE_80112038(0xD);
                i = 0;
                Boxing_FadeOutBgm_801121B4(0x96);
                Boxing_EmptyStub_8010A22C();

                do {
                    Boxing_FightFrame_8011493C();
                    i++;
                } while (i < 150);
            }
            break;
        }
    }

    return ret;
}
