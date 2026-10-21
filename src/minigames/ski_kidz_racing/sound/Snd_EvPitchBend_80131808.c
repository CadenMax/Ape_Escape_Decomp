#include "ctx.h"
#include "sound.h"

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern SndChannel *D_8018070C_sndChannel;
extern SpuRegs *D_8017EBB4_spuRegs;
extern u8 *D_8017EB94_sndSeqData;

extern s16 Snd_CalcPitch_8012FD68(u8, u8, s8, u8, s32);

void Snd_EvPitchBend_80131808(u8 seq) {
    SndSeq *sp;
    SndVoice *e;
    SpuVoiceRegs *q;
    s16 ret;
    u8 i;

    sp = D_8017EBB8_sndSeqs;
    sp += seq;
    D_8018070C_sndChannel->bend = D_8017EB94_sndSeqData[sp->pos + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30_sndVoices[i];
        if (e->midiCh == (sp->status & 0xF) && e->bank == sp->bank &&
            e->seq == seq && e->active == 1) {
            ret = Snd_CalcPitch_8012FD68((u8)e->root, (u8)e->note, (s8)e->fine,
                                D_8018070C_sndChannel->bend, (u8)e->bendRange);
            q = D_8017EBB4_spuRegs->voice;
            q += i;
            q->pitch = ret;
            e->bend = D_8017EB94_sndSeqData[sp->pos + 1];
        }
    }

    sp->pos += 2;
}
