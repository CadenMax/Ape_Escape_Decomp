#include "ctx.h"
#include "sound.h"

typedef struct SeqHdr {
    u8 volume;                          // sequence master volume (byte 0 of the sequence data)
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0xE - 0x4];
    s8 unkE;
    u8 unkF;
} SeqHdr;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SeqHdr *D_80170F48_sndCurData;
extern SndChannel *D_80170F4C_sndChannel;
extern void Snd_UpdateVoiceVolume_801265A0(u8, SndVoice *);

void Snd_SetChannelVolume_80126CB0(s16 seq, s16 ch, s16 vol) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    u8 i;

    p += seq;
    D_80170F48_sndCurData = (SeqHdr *)p->data;
    D_80170F4C_sndChannel = &((SndChannel *)p->data)[ch + 1];
    D_80170F4C_sndChannel->volume = vol;
    D_80170F4C_sndChannel->outVol = (vol * D_80170F48_sndCurData->volume) >> 7;

    for (i = 0; i < 0x18; i++) {
        SndVoice *e = &D_8016E370_sndVoices[i];
        if ((e->active == 1) && (e->isSE == 0) && (e->bank == p->bank) &&
            (e->seq == seq) && (e->midiCh == ch)) {
            Snd_UpdateVoiceVolume_801265A0(i, e);
        }
    }
}
