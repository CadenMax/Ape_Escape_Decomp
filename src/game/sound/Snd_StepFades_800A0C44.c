#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 *D_800B4EA4_sndCurData;

extern u8 Snd_LerpU8_800A0BEC(u8, u8, u8, u8);
extern void Snd_SetChannelVolume_800A10F8(s16, u8, u8);
extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_StopOrPauseSeq_800A2C4C(s16, s16);

void Snd_StepFades_800A0C44(u8 seq) {
    SndSeq *p;
    s16 count;
    u8 i;
    u8 j;

    p = D_800F5B80_sndSeqs;
    p += seq;
    count = 0;

    if (p->fading != 0) {
        if (p->fade.f.mOn[0] != 0) {
            D_800B4EA4_sndCurData = p->data;
            if (*D_800B4EA4_sndCurData != p->fade.f.mTarget[0]) {
                if (p->fade.f.mLeft[0] != 0) {
                    *D_800B4EA4_sndCurData = Snd_LerpU8_800A0BEC(p->fade.f.mTarget[0], p->fade.f.mFrom[0], p->fade.f.mLen[0], p->fade.f.mLeft[0]);
                    p->fade.f.mLeft[0]--;
                } else {
                    *D_800B4EA4_sndCurData = p->fade.f.mTarget[0];
                }

                Snd_SetSeqVolume_800A2508(seq, *D_800B4EA4_sndCurData);
                count++;
            }
        }

        D_800B4EA0_sndChannel = (SndChannel *)(p->data + 0x10);

        for (i = 0; i < 16; i++) {
            if (D_800B4EA0_sndChannel->volume != p->fade.f.target[i] && p->fade.f.on[i] == 1) {
                if (p->fade.f.left[i] != 0) {
                    D_800B4EA0_sndChannel->volume = Snd_LerpU8_800A0BEC(p->fade.f.target[i], p->fade.f.from[i], p->fade.f.len[i], p->fade.f.left[i]);
                    p->fade.f.left[i]--;
                } else {
                    D_800B4EA0_sndChannel->volume = p->fade.f.target[i];
                }

                Snd_SetChannelVolume_800A10F8(seq, i, D_800B4EA0_sndChannel->volume);
                count++;
            }

            D_800B4EA0_sndChannel++;
        }

        if (count == 0) {
            for (i = 0; i < 10; i++) {
                for (j = 0; j < 16; j++) {
                    p->fade.rows[i][j] = 0;
                }
            }

            if (p->fadeStop != 0) {
                p->fadeStop = 0;
                Snd_StopOrPauseSeq_800A2C4C(seq, 1);
            }

            p->fading = 0;
        }
    }
}
