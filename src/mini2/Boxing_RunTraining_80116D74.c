#include "ctx.h"

typedef struct Txt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Txt;

extern s16 D_800BCDFC;
extern s32 D_800BCE1C;
extern s16 D_800BCF46;
extern s16 D_800BCF30;
extern s16 D_800BCF32;
extern s16 D_800BCE04;
extern s16 D_800BCE16;
extern s16 D_800BCF18;
extern s16 D_800BCF40;
extern Txt D_8012EED4;

extern void Boxing_FadeOutBgm_801121B4(s32);
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern void Boxing_ResetRound_8010A19C(void);
extern s16 Boxing_FightFrame_8011493C(void);
extern s16 Boxing_PauseMenu_80115728();
extern void Boxing_ShowBanner_80104A04(s32, s32);
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_PrintText_80104BA4(Txt *);
extern void func_8010A22C(void);

s16 Boxing_RunTraining_80116D74(void) {
    s16 i;
    s16 ret;
    s16 v;

    Boxing_FadeOutBgm_801121B4(0x32);
    D_800BCDFC = 0;
    D_800BCE1C = -1;
    func_801196E4(0);
    func_801209D8(0);
    D_800BCF46 = 1;
    D_800BCF30 = 0;
    D_800BCF32 = 0;
    Boxing_PlayBgm_8011187C(0);
    i = 0;
    D_800BCE04 = (D_800BCE04 & 0xFF) | 0x600;
    Boxing_ResetRound_8010A19C();
    D_800BCE16 = 0;
    while (i < 100) {
        Boxing_FightFrame_8011493C();
        ret = Boxing_PauseMenu_80115728();
        if (ret != 0) {
            break;
        }
        if (D_800BCF46 != 0) {
            if (i == 0x5C) {
                Boxing_ShowBanner_80104A04(0, 0x25);
            }
            i++;
        }
    }
    if (ret == 0) {
        Boxing_PlaySE_80112038(0xD);
        D_800BCF18 = 0;
        D_800BCF40 = 0x32;
        D_800BCE16 = 0;
        D_800BCE04 = (D_800BCE04 & 0xFF) | 0x200;
        for (;;) {
            if (Boxing_FightFrame_8011493C() == 0) {
                ret = Boxing_PauseMenu_80115728(D_800BCF46);
                if (ret != 0) {
                    break;
                }
                v = D_800BCF18;
                D_8012EED4.unk6 = v / 10 + '0';
                D_8012EED4.unk8 = v % 10 + '0';
                Boxing_PrintText_80104BA4(&D_8012EED4);
                if (D_800BCF46 != 0) {
                    if (D_800BCF40 != 0) {
                        D_800BCF40--;
                    } else {
                        D_800BCF40 = 0x32;
                        if (++D_800BCF18 >= 60) {
                            goto fin;
                        }
                    }
                }
                if (!(D_800BCE04 & 0xC000)) {
                    continue;
                }
            }
        fin:
            if (ret == 0) {
                D_800BCE04 = (D_800BCE04 & 0xFF) | 0x600;
                Boxing_PlaySE_80112038(0xD);
                i = 0;
                Boxing_FadeOutBgm_801121B4(0x96);
                func_8010A22C();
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
