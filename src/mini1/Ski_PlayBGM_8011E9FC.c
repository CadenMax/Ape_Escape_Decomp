#include "ctx.h"

extern s16 D_800BCE3A_bgmSeq;
extern s16 D_800BCE3E_bgmIndex;
extern s16 D_800BCE42_bgmBank;
extern s16 D_800BCEE8_bgmFadeStep;
extern u16 D_800BCEF8_bgmVolume;
extern u8 *D_800BCF04_sndTables;
extern u8 *D_800BCF08_courseData;
extern void Snd_StopSeq_80134340(s32, s32);
extern s32 Snd_CloseSeq_80133714(s32);
extern void func_8012C4F8(s32);
extern s16 Snd_OpenSeq_801334E0(s32, u8 *);
extern void Snd_PlaySeq_801342A0(s32);
extern s32 Snd_SetSeqVolume_80133C00(s32, s32);

void Ski_PlayBGM_8011E9FC(s16 arg0) {
    s16 r;
    u8 *p;

    if (D_800BCE3A_bgmSeq >= 0) {
        Snd_StopSeq_80134340(D_800BCE3A_bgmSeq, 0);
        while (Snd_CloseSeq_80133714(D_800BCE3A_bgmSeq) < 0) {
            func_8012C4F8(0);
        }
    }
    D_800BCEF8_bgmVolume = 0x2000;
    D_800BCEE8_bgmFadeStep = 0;
    if (arg0 >= 0) {
        if (arg0 == 0) {
            p = D_800BCF08_courseData + ((s32 *)D_800BCF08_courseData)[3];
        } else {
            p = D_800BCF04_sndTables + ((s32 *)D_800BCF04_sndTables)[arg0 + 1];
        }
        D_800BCE3E_bgmIndex = arg0;
        do {
            r = Snd_OpenSeq_801334E0(D_800BCE42_bgmBank, p);
            D_800BCE3A_bgmSeq = r;
        } while (r < 0);
        Snd_PlaySeq_801342A0(r);
        while (Snd_SetSeqVolume_80133C00(D_800BCE3A_bgmSeq, (s16)D_800BCEF8_bgmVolume >> 7) < 0) {
            func_8012C4F8(0);
        }
    } else {
        D_800BCE3A_bgmSeq = -1;
        D_800BCE3E_bgmIndex = -1;
    }
}
