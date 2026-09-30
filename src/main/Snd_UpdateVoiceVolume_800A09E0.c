#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} UnkE1930;

typedef struct {
    s32 unk0;
    UnkE1930 *unk4;
    s32 unk8;
} UnkE1240;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
} UnkB4EA0;

extern SndVoice D_800E08B0_sndVoices[];
extern SndSeq D_800F5B80_sndSeqs[];
extern UnkE1240 D_800E1240_sndBanks[];
extern UnkE1930 *D_800E1930_sndBankHeader;
extern UnkB4EA0 *D_800B4EA0_sndChannel;
extern u8 *D_800E1934_spuRegs;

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
        D_800E1930_sndBankHeader = D_800E1240_sndBanks[f->bank].unk4;
        D_800B4EA0_sndChannel = (UnkB4EA0 *)((u8 *)D_800E1240_sndBanks[f->bank].unk4 + D_800E1930_sndBankHeader->unk20 + (e->midiCh * 16 + 16));
    } else {
        D_800B4EA0_sndChannel = (UnkB4EA0 *)(f->data + (e->midiCh * 16 + 16));
    }
    D_800E08B0_sndVoices[voice].volChan = D_800B4EA0_sndChannel->unkE;
    off = voice * 16;
    *(s16 *)(D_800E1934_spuRegs + off) = Snd_VoiceSpuVolume_800A0B44(voice, 0);
    *(s16 *)(D_800E1934_spuRegs + off + 2) = Snd_VoiceSpuVolume_800A0B44(voice, 1);
}
