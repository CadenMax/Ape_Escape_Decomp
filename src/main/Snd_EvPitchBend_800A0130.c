#include "ctx.h"
#include "sound.h"

typedef struct StructE1934 {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
} StructE1934;

typedef struct StructB4EA0 {
    u8 pad0[0xA];
    u8 unkA;
} StructB4EA0;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern StructE1934 *D_800E1934_spuRegs;
extern StructB4EA0 *D_800B4EA0_sndChannel;
extern u8 *D_800E1914_sndSeqData;

extern s16 Snd_CalcPitch_8009E674(s32, s32, s32, s32, s32);

void Snd_EvPitchBend_800A0130(u8 arg0) {
    SndSeq *sp;
    SndVoice *ep;
    StructE1934 *tp;
    s16 res;
    u16 i;

    sp = D_800F5B80_sndSeqs;
    sp += arg0;
    D_800B4EA0_sndChannel->unkA = D_800E1914_sndSeqData[sp->pos + 1];
    for (i = 0; i < 0x18; i++) {
        ep = D_800E08B0_sndVoices + i;
        if (ep->midiCh == (sp->status & 0xF) && ep->bank == sp->bank &&
            ep->seq == arg0 && ep->active == 1) {
            res = Snd_CalcPitch_8009E674((u8)ep->root, (u8)ep->note, (s8)ep->fine,
                                D_800B4EA0_sndChannel->unkA, (u8)ep->bendRange);
            tp = D_800E1934_spuRegs;
            tp += i;
            tp->unk4 = res;
            ep->bend = D_800E1914_sndSeqData[sp->pos + 1];
        }
    }
    sp->pos += 2;
}
