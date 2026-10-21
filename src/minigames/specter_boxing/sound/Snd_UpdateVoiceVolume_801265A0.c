#include "ctx.h"
#include "sound.h"

extern SndVoice D_8016E370_sndVoices[];
extern SndSeq D_8016F3F8_sndSeqs[];
extern SndBank D_8016ED00_sndBanks[];
extern SndBankHdr *D_8016F3F0_sndBankHeader;
extern SpuRegs *D_8016F3F4_spuRegs;
extern SndChannel *D_80170F4C_sndChannel;

extern s16 Snd_VoiceSpuVolume_80126704(s32, s32);

void Snd_UpdateVoiceVolume_801265A0(u8 voice) {
    SndSeq *b;
    SndVoice *base;
    SndVoice *ent;
    s32 off;

    b = D_8016F3F8_sndSeqs;
    base = D_8016E370_sndVoices;
    ent = &base[voice];
    b += ent->seq;

    if (ent->isSE != 0) {
        D_8016F3F0_sndBankHeader = D_8016ED00_sndBanks[b->bank].hdr;
        D_80170F4C_sndChannel = (SndChannel *)((u8 *)D_8016ED00_sndBanks[b->bank].hdr + D_8016F3F0_sndBankHeader->seProgOff + (ent->midiCh * 0x10 + 0x10));
    } else {
        D_80170F4C_sndChannel = (SndChannel *)((u8 *)b->data + (ent->midiCh * 0x10 + 0x10));
    }

    D_8016E370_sndVoices[voice].volChan = D_80170F4C_sndChannel->outVol;
    off = voice * 0x10;
    ((SpuVoiceRegs *)((u8 *)D_8016F3F4_spuRegs + off))->volL = Snd_VoiceSpuVolume_80126704(voice, 0);
    ((SpuVoiceRegs *)((u8 *)D_8016F3F4_spuRegs + off))->volR = Snd_VoiceSpuVolume_80126704(voice, 1);
}
