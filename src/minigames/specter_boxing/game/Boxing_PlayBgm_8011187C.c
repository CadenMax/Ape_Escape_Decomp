#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s32 off[1];
} Hdr;

extern s16 D_80135DC0_bgmSeq;
extern s16 D_80135DC2_bgmIndex;
extern s16 D_80135DC8_bgmBank;
extern s16 D_80135DCA_bgmFadeStep;
extern u16 D_80135DCC_bgmVolume;
extern Hdr *D_80135DBC_bxsndf;
extern void Snd_StopOrPauseSeq_80128820(s16 seq, s16 mode);
extern s16 Snd_CloseSeq_80127BF4(s16 seq);
extern void VSync(s32);
extern s16 Snd_OpenSeq_801279C0(s16 id, u8 *data);
extern void Snd_PlaySeq_80128780(s16 seq);
extern s16 Snd_SetSeqVolume_801280E0(s16 seq, s16 vol);

void Boxing_PlayBgm_8011187C(s16 idx) {
    s16 r;

    if (D_80135DC0_bgmSeq >= 0) {
        Snd_StopOrPauseSeq_80128820(D_80135DC0_bgmSeq, 0);

        while (Snd_CloseSeq_80127BF4(D_80135DC0_bgmSeq) < 0) {
            VSync(0);
        }
    }

    D_80135DCC_bgmVolume = 0x1C00;
    D_80135DCA_bgmFadeStep = 0;

    if (idx >= 0) {
        D_80135DC2_bgmIndex = idx;

        do {
            r = Snd_OpenSeq_801279C0(D_80135DC8_bgmBank, (u8 *)D_80135DBC_bxsndf + ((s32 *)D_80135DBC_bxsndf)[idx + 2]);
            D_80135DC0_bgmSeq = r;
        } while (r < 0);

        Snd_PlaySeq_80128780(r);

        while (Snd_SetSeqVolume_801280E0(D_80135DC0_bgmSeq, (s16)D_80135DCC_bgmVolume >> 7) < 0) {
            VSync(0);
        }
    } else {
        D_80135DC0_bgmSeq = -1;
        D_80135DC2_bgmIndex = -1;
    }
}
