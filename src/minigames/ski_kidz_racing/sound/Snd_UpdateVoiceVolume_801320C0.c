#include "ctx.h"
#include "sound.h"

typedef struct StructG {
    u8 unk0[0x10];
    SndChannel channels[1];             // channel records at +0x10
} StructG;

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern SndBank D_8017E4C0_sndBanks[];
extern SndBankHdr *D_8017EBB0_sndBankHeader;
extern SndChannel *D_8018070C_sndChannel;
extern SpuRegs *D_8017EBB4_spuRegs;
extern s16 Snd_VoiceSpuVolume_80132224(s32 arg0, s32 arg1);

void Snd_UpdateVoiceVolume_801320C0(u8 voice) {
    SndVoice *tblA;
    SndVoice *a;
    SndSeq *b;
    s32 off;

    b = D_8017EBB8_sndSeqs;
    tblA = D_8017DB30_sndVoices;
    a = &tblA[voice];
    b = &b[a->seq];

    if (a->isSE != 0) {
        D_8017EBB0_sndBankHeader = D_8017E4C0_sndBanks[b->bank].hdr;
        D_8018070C_sndChannel = &((StructG *)((u8 *)D_8017E4C0_sndBanks[b->bank].hdr + D_8017EBB0_sndBankHeader->seProgOff))->channels[a->midiCh];
    } else {
        D_8018070C_sndChannel = &((StructG *)b->data)->channels[a->midiCh];
    }

    D_8017DB30_sndVoices[voice].volChan = D_8018070C_sndChannel->outVol;
    off = voice * 16;
    ((SpuVoiceRegs *)((u8 *)D_8017EBB4_spuRegs + off))->volL = Snd_VoiceSpuVolume_80132224(voice, 0);
    ((SpuVoiceRegs *)((u8 *)D_8017EBB4_spuRegs + off))->volR = Snd_VoiceSpuVolume_80132224(voice, 1);
}
