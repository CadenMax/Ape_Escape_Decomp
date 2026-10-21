#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern u8 *D_800B4EA4_sndCurData;
extern SndChannel *D_800B4EA0_sndChannel;

extern void Snd_UpdateVoiceVolume_800A09E0(u16, SndVoice *);

void Snd_SetChannelVolume_800A10F8(s16 seq, s16 ch, s16 vol) {
    SndSeq *sp;
    u32 base;
    SndVoice *ep;
    u16 i;
    u16 state;

    sp = D_800F5B80_sndSeqs;
    sp += seq;
    base = (u32) D_800E08B0_sndVoices;
    D_800B4EA4_sndCurData = sp->data;
    D_800B4EA0_sndChannel = (SndChannel *) (sp->data + (ch * 0x10 + 0x10));
    D_800B4EA0_sndChannel->volume = vol;
    D_800B4EA0_sndChannel->outVol = (vol * *D_800B4EA4_sndCurData) >> 7;
    i = 0;
    state = 1;

    for (; i < 0x18; i++) {
        ep = (SndVoice *) (i * sizeof(SndVoice) + base);
        if (ep->active == state && ep->isSE == 0 && ep->bank == sp->bank &&
            ep->seq == seq && ep->midiCh == ch) {
            Snd_UpdateVoiceVolume_800A09E0(i, ep);
        }
    }
}
