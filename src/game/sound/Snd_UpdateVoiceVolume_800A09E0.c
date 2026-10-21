#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[];
extern SndSeq D_800F5B80_sndSeqs[];
extern SndBank D_800E1240_sndBanks[];
extern SndBankHdr *D_800E1930_sndBankHeader;
extern SndChannel *D_800B4EA0_sndChannel;
extern SpuRegs *D_800E1934_spuRegs;

extern s16 Snd_VoiceSpuVolume_800A0B44(s32, s32);

void Snd_UpdateVoiceVolume_800A09E0(u16 voice) {
    SndSeq *f;
    SndVoice *base;
    SndVoice *e;
    s32 off;

    f = D_800F5B80_sndSeqs;
    base = D_800E08B0_sndVoices;
    e = &base[voice];
    f += e->seq;

    if (e->isSE != 0) {
        D_800E1930_sndBankHeader = D_800E1240_sndBanks[f->bank].hdr;
        D_800B4EA0_sndChannel = (SndChannel *)((u8 *)D_800E1240_sndBanks[f->bank].hdr + D_800E1930_sndBankHeader->seProgOff + (e->midiCh * 16 + 16));
    } else {
        D_800B4EA0_sndChannel = (SndChannel *)(f->data + (e->midiCh * 16 + 16));
    }

    D_800E08B0_sndVoices[voice].volChan = D_800B4EA0_sndChannel->outVol;
    off = voice * 16;
    ((SpuVoiceRegs *)((u8 *)D_800E1934_spuRegs + off))->volL = Snd_VoiceSpuVolume_800A0B44(voice, 0);
    ((SpuVoiceRegs *)((u8 *)D_800E1934_spuRegs + off))->volR = Snd_VoiceSpuVolume_800A0B44(voice, 1);
}
