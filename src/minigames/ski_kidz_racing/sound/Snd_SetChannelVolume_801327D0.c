#include "ctx.h"
#include "sound.h"

typedef struct StructB {
    u8 masterVol;                       // sequence master volume (data +0)
    u8 pad1[0xF];
    SndChannel channels[1];             // the 16 channel records (data +0x10)
} StructB;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern StructB *D_80180708_sndCurData;
extern SndChannel *D_8018070C_sndChannel;

extern void Snd_UpdateVoiceVolume_801320C0(u8);

void Snd_SetChannelVolume_801327D0(s16 seq, s16 ch, s16 vol) {
    SndSeq *a;
    SndVoice *c;
    u8 i;

    a = D_8017EBB8_sndSeqs;
    a = &a[seq];
    D_80180708_sndCurData = (StructB *)a->data;
    D_8018070C_sndChannel = &((StructB *)a->data)->channels[ch];
    D_8018070C_sndChannel->volume = vol;
    D_8018070C_sndChannel->outVol = (vol * D_80180708_sndCurData->masterVol) >> 7;

    for (i = 0; i < 0x18; i++) {
        c = &D_8017DB30_sndVoices[i];
        if (c->active == 1 && c->isSE == 0 && c->bank == a->bank && c->seq == seq && c->midiCh == ch) {
            Snd_UpdateVoiceVolume_801320C0(i);
        }
    }
}
