#include "ctx.h"
#include "sound.h"

typedef struct SeqHdr {
    u8 masterVol;                       // sequence master volume (data +0)
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0xC];
} SeqHdr;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SeqHdr *D_80180708_sndCurData;
extern SndChannel *D_8018070C_sndChannel;

extern u8 Snd_LerpU8_801322CC(u8, u8, u8, u8);
extern void Snd_SetSeqVolume_80133C00(u8, u8);
extern void Snd_SetChannelVolume_801327D0(s16, u8, u8);
extern void Snd_StopOrPauseSeq_80134340(u8, s32);

void Snd_StepFades_80132328(u8 seq) {
    SndSeq *p;
    u8 i;
    u8 j;
    u8 count;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    count = 0;

    if (p->fading == 0) {
        return;
    }

    if (p->fade.f.mOn[0] != 0) {
        D_80180708_sndCurData = (SeqHdr *)p->data;
        if (D_80180708_sndCurData->masterVol != p->fade.f.mTarget[0]) {
            if (p->fade.f.mLeft[0] != 0) {
                D_80180708_sndCurData->masterVol = Snd_LerpU8_801322CC(p->fade.f.mTarget[0], p->fade.f.mFrom[0], p->fade.f.mLen[0], p->fade.f.mLeft[0]);
                p->fade.f.mLeft[0]--;
            } else {
                D_80180708_sndCurData->masterVol = p->fade.f.mTarget[0];
            }

            Snd_SetSeqVolume_80133C00(seq, D_80180708_sndCurData->masterVol);
            count++;
        }
    }

    D_8018070C_sndChannel = ((SndChannel *)p->data) + 1;

    for (i = 0; i < 0x10; i++) {
        if (D_8018070C_sndChannel->volume != p->fade.f.target[i] && p->fade.f.on[i] == 1) {
            if (p->fade.f.left[i] != 0) {
                D_8018070C_sndChannel->volume = Snd_LerpU8_801322CC(p->fade.f.target[i], p->fade.f.from[i], p->fade.f.len[i], p->fade.f.left[i]);
                p->fade.f.left[i]--;
            } else {
                D_8018070C_sndChannel->volume = p->fade.f.target[i];
            }

            Snd_SetChannelVolume_801327D0(seq, i, D_8018070C_sndChannel->volume);
            count++;
        }

        D_8018070C_sndChannel++;
    }

    if (count == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 0x10; j++) {
                p->fade.rows[i][j] = 0;
            }
        }

        if (p->fadeStop != 0) {
            p->fadeStop = 0;
            Snd_StopOrPauseSeq_80134340(seq, 1);
        }

        p->fading = 0;
    }
}
