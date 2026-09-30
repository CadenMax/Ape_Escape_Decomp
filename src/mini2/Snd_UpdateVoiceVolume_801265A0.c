#include "ctx.h"
#include "sound.h"

typedef struct Unk8016F3F0 {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF[0x11];
    /* 0x20 */ s32 unk20;
} Unk8016F3F0;

typedef struct Unk8016ED00 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Unk8016F3F0 *unk4;
    /* 0x08 */ s32 unk8;
} Unk8016ED00;

extern SndVoice D_8016E370_sndVoices[];
extern SndSeq D_8016F3F8_sndSeqs[];
extern Unk8016ED00 D_8016ED00_sndBanks[];
extern Unk8016F3F0 *D_8016F3F0_sndBankHeader;
extern u8 *D_8016F3F4_spuRegs;
extern Unk8016F3F0 *D_80170F4C_sndChannel;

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
        D_8016F3F0_sndBankHeader = D_8016ED00_sndBanks[b->bank].unk4;
        D_80170F4C_sndChannel = (Unk8016F3F0 *)((u8 *)D_8016ED00_sndBanks[b->bank].unk4 + D_8016F3F0_sndBankHeader->unk20 + (ent->midiCh * 0x10 + 0x10));
    } else {
        D_80170F4C_sndChannel = (Unk8016F3F0 *)((u8 *)b->data + (ent->midiCh * 0x10 + 0x10));
    }
    D_8016E370_sndVoices[voice].volChan = D_80170F4C_sndChannel->unkE;
    off = voice * 0x10;
    *(s16 *)(D_8016F3F4_spuRegs + off) = Snd_VoiceSpuVolume_80126704(voice, 0);
    *(s16 *)(D_8016F3F4_spuRegs + off + 2) = Snd_VoiceSpuVolume_80126704(voice, 1);
}
