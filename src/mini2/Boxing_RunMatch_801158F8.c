#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x36A];
    s16 unk36C;
    u8 pad36E[0x34];
    s16 unk3A2;
    u8 pad3A4[0x484];
} Ent;

typedef struct Txt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Txt;

extern s16 D_800BCE04;
extern s16 D_800BCF46;
extern s16 D_800BCF30;
extern s16 D_800BCF32;
extern u8 *D_800BCE4C;
extern s16 D_800BCE16;
extern s32 D_800BCE88;
extern s16 D_800BCDFC;
extern s32 D_800BCE1C;
extern s16 D_800BCF1A;
extern s16 D_800BCF18;
extern s16 D_800BCF40;
extern s16 D_800BCE98[4];
extern s16 D_800BCE84;
extern s16 D_800BCF2E;
extern s16 D_800BCF42;
extern void (*D_800BCF14)(void);
extern u16 D_80135DC4 __attribute__((section(".data")));
extern Ent D_80146380[];
extern u16 D_8012EEE0[];
extern u16 func_8012EF08[];
extern Txt D_8012EEC0;
extern u16 D_8012EF4C[];
extern u16 D_8012EF68[];
extern u16 D_8012EF84[];
extern u16 D_8012EF2C[];
extern u16 D_8012EFA0[];
extern u16 D_8012EFB0[];
extern u16 D_8012EFC0[];
extern u16 D_8012EFD0[];
extern Txt D_8012F0B4;
extern Txt func_8012F0C8;

extern void Boxing_FadeOutBgm_801121B4(s32);
extern void Boxing_ResetBoxerAnims_8010A254(void);
extern u16 Boxing_Rand_80111D38(void);
extern void Boxing_StartAnimScript_8010A3CC(Ent *, u16 *);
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
    D_800BCF46 = 1;
    D_800BCF30 = 0;
    D_800BCF32 = 0;
    D_800BCE04 = (D_800BCE04 & 0x10FF) | 0x500;
    i = 0;
    Boxing_ResetBoxerAnims_8010A254();
    r = Boxing_Rand_80111D38() & 0x1FF;
    d = r - 0x100;
    k = d & 1;
    D_8012EEE0[4] = r + 0x700;
    func_8012EF08[4] = 0x800 - d;
    Boxing_StartAnimScript_8010A3CC(&D_80146380[k], D_8012EEE0);
    k ^= 1;
    Boxing_StartAnimScript_8010A3CC(&D_80146380[k], func_8012EF08);
    D_800BCE16 = 0;
    Boxing_ResetCameraSweep_80110388();
    do {
        Boxing_DrawNameplate_80103F14(D_800BCE4C + 0x38, 0x14, 0x48, D_80146380[0].unk3A2);
        Boxing_DrawNameplate_80103F14(D_800BCE4C + 0x38, 0x94, 0x94, D_80146380[1].unk3A2);
        Boxing_DrawNameplate_80103F14(D_800BCE4C + 0x38, 0x8C, 0x6C, 0x14);
        Boxing_ScriptedSplitFrame_80114CA4();
        if (D_800BCE88 & 0x860) {
            break;
        }
    } while (++i < 0x190);
    Boxing_ResetBoxerPositions_8010A298();
    D_800BCDFC = 0;
    D_800BCE1C = -1;
    func_801196E4(0);
    func_801209D8(0);
    Boxing_PlayBgm_8011187C(0);
    t = &D_8012EEC0;
    D_800BCF1A = 0;
    do {
        D_800BCF46 = 1;
        D_800BCF30 = 0;
        D_800BCF32 = 0;
        if (D_800BCF1A != 0) {
            D_800BCE04 = (D_800BCE04 & 0x10FF) | 0x300;
            i = 0;
            Boxing_ResetBoxerAnims_8010A254();
            D_800BCE16 = 0;
            Boxing_ResetCameraSweep_80110388();
            do {
                if (i < 0xC8) {
                    Boxing_DrawSprite_80101F00(D_800BCE4C + 0x34, 0x80A0, 0x8080, 0xB);
                }
                Boxing_SplitViewFrame_80114B30();
                if ((ret = Boxing_PauseMenu_80115728()) != 0) {
                    break;
                }
                if (D_800BCF46 != 0) {
                    i++;
                }
            } while (i < 0x1F4);
            if (ret != 0) {
                goto end;
            }
        }
        D_800BCE04 = (D_800BCE04 & 0x10FF) | 0x600;
        Boxing_ShowBanner_80104A04(D_800BCF1A + 1, 0x5A);
        i = 0;
        Boxing_ResetRound_8010A19C();
        D_800BCE16 = 0;
        do {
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
                do {} while (0);
            }
        } while (i < 100);
        if (ret != 0) {
            goto end;
        }
        Boxing_PlaySE_80112038(0xD);
        D_800BCF18 = 0;
        D_800BCF40 = 0x32;
        D_800BCE16 = 0;
        D_800BCE04 = (D_800BCE04 & 0x10FF) | 0x200;
        for (;;) {
            if (Boxing_FightFrame_8011493C() == 0) {
                ret = Boxing_PauseMenu_80115728(D_800BCF46);
                if (ret != 0) {
                    break;
                }
                t->unk8 = D_800BCF1A + '1';
                t->unkC = D_800BCF18 / 10 + '0';
                t->unkE = D_800BCF18 % 10 + '0';
                Boxing_PrintText_80104BA4(t);
                if (D_800BCF46 != 0) {
                    if (D_800BCF40 != 0) {
                        D_800BCF40--;
                    } else {
                        D_800BCF40 = 0x32;
                        if (++D_800BCF18 >= 60) {
                            break;
                        }
                    }
                }
                if (!(D_800BCE04 & 0xC000)) {
                    continue;
                }
            }
            break;
        }
        if (D_800BCE04 & 0xC000) {
            break;
        }
        m = D_800BCF18 * 3 + D_800BCF40; m = D_800BCF30 * 5 + D_800BCF32; m = D_800BCE16 * 7 + D_800BCF2E; m = D_800BCF42 * 9 + D_800BCE84; m = D_800BCF46 * 11 + D_800BCF1A; m = D_800BCE04 * 13 + D_800BCF30; m = D_800BCF32 * 15 + D_800BCF18; m = D_800BCF40 * 17 + D_800BCF2E;
        i = 0;
        D_800BCE04 = (D_800BCE04 & 0x10FF) | 0x600;
        D_800BCE98[D_800BCF1A] = D_80135DC4;
        func_8010A22C();
        do {
            Boxing_FightFrame_8011493C();
            ret = Boxing_PauseMenu_80115728();
            if (ret != 0) {
                break;
            }
            if (D_800BCF46 != 0) {
                if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
                    Boxing_PlaySE_80112038(0xD);
                }
                i++;
                do {} while (0);
            }
        } while (i < 100);
        if (ret != 0) {
            goto end;
        }
    } while (++D_800BCF1A < 3);
    if (ret != 0) {
        goto end;
    }
    Boxing_RefillHealth_8010A234();
    if (D_800BCF1A >= 3) {
        cnt = 0;
        for (k = 0; k < 3; k++) {
            if (D_800BCE98[k] > 0) {
                cnt++;
            }
            if (D_800BCE98[k] < 0) {
                cnt--;
            }
        }
        D_800BCE04 |= 0xC000;
        if (cnt > 0) {
            D_800BCE04 &= 0xBFFF;
        }
        if (cnt < 0) {
            D_800BCE04 &= 0x7FFF;
        }
        i = cnt;
        D_800BCF1A = 4;
        D_800BCF18 = 0;
        D_800BCE04 = (D_800BCE04 & 0xD0FF) | 0xC00;
        for (k = 0; k < 2; k++) {
            if (D_800BCE04 & (0x4000 << k)) {
                if (i == -1 || i == 1) {
                    p = D_8012EF4C;
                } else if ((k ^ cnt) & 1) {
                    p = D_8012EF68;
                } else {
                    p = D_8012EF84;
                }
            } else {
                p = D_8012EF2C;
            }
            Boxing_StartAnimScript_8010A3CC(&D_80146380[k], p);
        }
        switch (D_800BCE04 & 0xC000) {
        case 0x8000:
            D_800BCE84 = 0;
            break;
        case 0x4000:
            D_800BCE84 = 1;
            break;
        default:
            D_800BCE84 = 2;
            break;
        }
        Boxing_FadeOutBgm_801121B4(0xC8);
        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380[D_800BCE84 & 1].unk3A2) / 2;
        D_800BCE16 = 0;
        Boxing_ResetCameraSweep_80110388();
        do {
            if (i < 0x57) {
                Boxing_DrawSprite_80101F00(D_800BCE4C + 0x38, 0x80A0, 0x8080, 0x1B);
            }
            if (i >= 0x64) {
                if (D_800BCE84 < 2) {
                    Boxing_PrintText_80104BA4(&D_8012F0B4);
                    Boxing_DrawNameplate_80103F14(D_800BCE4C + 0x38, x, 0x68, D_80146380[D_800BCE84].unk3A2);
                } else {
                    Boxing_PrintText_80104BA4(&func_8012F0C8);
                }
            }
            Boxing_ScriptedSplitFrame_80114CA4();
            if (i >= 0x96 && (D_800BCE88 & 0x860)) {
                break;
            }
        } while (++i < 0x1F4);
        D_800BCF14 = Boxing_ScriptedSplitFrame_80114CA4;
    } else {
        Txt *t2;
        t2 = &D_8012EEC0;
        D_800BCF2E++;
        i = 0;
        D_800BCE16 = 0;
        D_800BCE04 = (D_800BCE04 & 0xD0FF) | 0x800;
    lp2:
        {
            if (i == 1 || i == 0xC || i == 0x16 || i == 0x21) {
                Boxing_PlaySE_80112038(0xD);
            }
            Boxing_FightFrame_8011493C();
            t2->unk8 = D_800BCF1A + '1';
            t2->unkC = D_800BCF18 / 10 + '0';
            t2->unkE = D_800BCF18 % 10 + '0';
            Boxing_PrintText_80104BA4(t2);
            if ((u16)(i - 0x29) < 0x3B && ((D_80146380[0].unk0 | D_80146380[1].unk0) & 0x20)) {
                i = 0x64;
                do {} while (0);
            }
        }
        if (++i < 0xC8) goto lp2;
        Boxing_FadeOutBgm_801121B4(0x96);
        for (k = 0; k < 2; k++) {
            f = D_800BCE04;
            if (!(f & (0x4000 << k))) {
                p = D_8012EFA0;
                m = D_80146380[k].unk36C;
                if (m != 0) {
                    p = D_8012EFB0;
                }
                if (m >= 0x21) {
                    p = D_8012EFC0;
                }
                if (!(f & 0x1000) && k == 0 && D_800BCF42 < 2) {
                    p = D_8012EFD0;
                }
                Boxing_StartAnimScript_8010A3CC(&D_80146380[k], p);
            }
        }
        Boxing_StartCameraOrbit_80110364(0x80);
        switch (D_800BCE04 & 0xC000) {
        case 0x8000:
            D_800BCE84 = 0;
            break;
        case 0x4000:
            D_800BCE84 = 1;
            break;
        default:
            D_800BCE84 = 2;
            break;
        }
        i = 0;
        x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380[D_800BCE84 & 1].unk3A2) / 2;
        do {
            if (D_800BCE84 < 2) {
                Boxing_PrintText_80104BA4(&D_8012F0B4);
                Boxing_DrawNameplate_80103F14(D_800BCE4C + 0x38, x, 0x68, D_80146380[D_800BCE84].unk3A2);
            } else {
                Boxing_PrintText_80104BA4(&func_8012F0C8);
            }
            Boxing_ResultFrame_80114E44();
            if (D_800BCE88 & 0x860) {
                break;
            }
        } while (++i < 0x1F4);
        D_800BCF14 = Boxing_ResultFrame_80114E44;
    }
    if (!(D_800BCE04 & 0x1000) && D_800BCE84 > 0) {
        for (i = 0; i < 0x1F4; i++) {
            if (i >= 0x64) {
                Boxing_DrawSprite_80101F00(D_800BCE4C + 0x34, 0x80A0, 0x8080, 0x12);
            }
            D_800BCF14();
            if (i >= 0xC8 && (D_800BCE88 & 0x800)) {
                break;
            }
        }
    }
    switch (D_800BCE04 & 0xC000) {
    case 0x8000:
        D_800BCE84 = 0;
        break;
    case 0x4000:
        D_800BCE84 = 1;
        break;
    default:
        D_800BCE84 = 2;
        break;
    }
    return ret;
end:
    return ret;
}
