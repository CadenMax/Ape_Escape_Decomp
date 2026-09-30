#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s32 off[1];
} Hdr;

extern s16 D_800BCEBC_bgmSeq;
extern s16 D_800BCEBE_bgmIndex;
extern s16 D_800BCEC4_bgmBank;
extern s16 D_800BCEC6_bgmFadeStep;
extern u16 D_800BCEC8_bgmVolume;
extern Hdr *D_800BCEB8_sndHeaders;
extern void Snd_StopSeq_80128820(s32, s32);
extern s16 Snd_CloseSeq_80127BF4(s32);
extern void func_801209D8(s32);
extern s16 Snd_OpenSeq_801279C0(s32, u8 *);
extern void Snd_PlaySeq_80128780(s32);
extern s16 Snd_SetSeqVolume_801280E0(s32, s32);

void Boxing_PlayBgm_8011187C(s16 arg0) {
    s16 r;

    if (D_800BCEBC_bgmSeq >= 0) {
        Snd_StopSeq_80128820(D_800BCEBC_bgmSeq, 0);
        while (Snd_CloseSeq_80127BF4(D_800BCEBC_bgmSeq) < 0) {
            func_801209D8(0);
        }
    }
    D_800BCEC8_bgmVolume = 0x1C00;
    D_800BCEC6_bgmFadeStep = 0;
    if (arg0 >= 0) {
        D_800BCEBE_bgmIndex = arg0;
        do {
            r = Snd_OpenSeq_801279C0(D_800BCEC4_bgmBank, (u8 *)D_800BCEB8_sndHeaders + ((s32 *)D_800BCEB8_sndHeaders)[arg0 + 2]);
            D_800BCEBC_bgmSeq = r;
        } while (r < 0);
        Snd_PlaySeq_80128780(r);
        while (Snd_SetSeqVolume_801280E0(D_800BCEBC_bgmSeq, (s16)D_800BCEC8_bgmVolume >> 7) < 0) {
            func_801209D8(0);
        }
    } else {
        D_800BCEBC_bgmSeq = -1;
        D_800BCEBE_bgmIndex = -1;
    }
}
