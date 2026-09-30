#include "ctx.h"
#include "sound.h"

typedef struct StructF {
    u8 unk0[0xE];
    u8 unkE;
    u8 unkF;
} StructF;

typedef struct StructG {
    u8 unk0[0x10];
    StructF unk10[1];
} StructG;

typedef struct StructE {
    u8 unk0[0x20];
    s32 unk20;
} StructE;

typedef struct StructC {
    s32 unk0;
    StructE *unk4;
    s32 unk8;
} StructC;

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern StructC D_8017E4C0_sndBanks[];
extern StructE *D_8017EBB0_sndBankHeader;
extern StructF *D_8018070C_sndChannel;
extern s16 *D_8017EBB4_spuRegs;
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
        D_8017EBB0_sndBankHeader = D_8017E4C0_sndBanks[b->bank].unk4;
        D_8018070C_sndChannel = &((StructG *)((u8 *)D_8017E4C0_sndBanks[b->bank].unk4 + D_8017EBB0_sndBankHeader->unk20))->unk10[a->midiCh];
    } else {
        D_8018070C_sndChannel = &((StructG *)b->data)->unk10[a->midiCh];
    }
    D_8017DB30_sndVoices[voice].volChan = D_8018070C_sndChannel->unkE;
    off = voice * 16;
    *(s16 *)((u8 *)D_8017EBB4_spuRegs + off) = Snd_VoiceSpuVolume_80132224(voice, 0);
    *(s16 *)((u8 *)D_8017EBB4_spuRegs + off + 2) = Snd_VoiceSpuVolume_80132224(voice, 1);
}
