#include "ctx.h"
#include "sound.h"

typedef struct SeqHdr {
    u8 volume;                          // sequence master volume (byte 0 of the sequence data)
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0xC];
} SeqHdr;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SeqHdr *D_80170F48_sndCurData;
extern SndChannel *D_80170F4C_sndChannel;

extern u8 Snd_LerpU8_801267AC(u8, u8, u8, u8);
extern void Snd_SetSeqVolume_801280E0(u8, u8);
extern void Snd_SetChannelVolume_80126CB0(s16, u8, u8);
extern void Snd_StopOrPauseSeq_80128820(u8, s32);

void Snd_StepFades_80126808(u8 seq) {
    SndSeq *p;
    u8 i;
    u8 j;
    u8 count;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    count = 0;

    if (p->fading == 0) {
        return;
    }

    if (p->fade.f.mOn[0] != 0) {
        D_80170F48_sndCurData = (SeqHdr *)p->data;
        if (D_80170F48_sndCurData->volume != p->fade.f.mTarget[0]) {
            if (p->fade.f.mLeft[0] != 0) {
                D_80170F48_sndCurData->volume = Snd_LerpU8_801267AC(p->fade.f.mTarget[0], p->fade.f.mFrom[0], p->fade.f.mLen[0], p->fade.f.mLeft[0]);
                p->fade.f.mLeft[0]--;
            } else {
                D_80170F48_sndCurData->volume = p->fade.f.mTarget[0];
            }

            Snd_SetSeqVolume_801280E0(seq, D_80170F48_sndCurData->volume);
            count++;
        }
    }

    D_80170F4C_sndChannel = (SndChannel *)p->data + 1;

    for (i = 0; i < 0x10; i++) {
        if (D_80170F4C_sndChannel->volume != p->fade.f.target[i] && p->fade.f.on[i] == 1) {
            if (p->fade.f.left[i] != 0) {
                D_80170F4C_sndChannel->volume = Snd_LerpU8_801267AC(p->fade.f.target[i], p->fade.f.from[i], p->fade.f.len[i], p->fade.f.left[i]);
                p->fade.f.left[i]--;
            } else {
                D_80170F4C_sndChannel->volume = p->fade.f.target[i];
            }

            Snd_SetChannelVolume_80126CB0(seq, i, D_80170F4C_sndChannel->volume);
            count++;
        }

        D_80170F4C_sndChannel++;
    }

    if (count == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 0x10; j++) {
                p->fade.rows[i][j] = 0;
            }
        }

        if (p->fadeStop != 0) {
            p->fadeStop = 0;
            Snd_StopOrPauseSeq_80128820(seq, 1);
        }

        p->fading = 0;
    }
}
