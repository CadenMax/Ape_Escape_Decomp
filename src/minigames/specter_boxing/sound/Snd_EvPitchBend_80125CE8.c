#include "ctx.h"
#include "sound.h"

extern SndVoice D_8016E370_sndVoices[];
extern SndSeq D_8016F3F8_sndSeqs[];
extern SndChannel *D_80170F4C_sndChannel;
extern SpuRegs *D_8016F3F4_spuRegs;
extern u8 *D_8016F3D4_sndSeqData;

extern s16 Snd_CalcPitch_80124248(u8, u8, s8, u8, s32);

void Snd_EvPitchBend_80125CE8(u8 seq) {
    SndSeq *sp;
    SndVoice *e;
    SpuVoiceRegs *q;
    s16 ret;
    u8 i;

    sp = D_8016F3F8_sndSeqs;
    sp += seq;
    D_80170F4C_sndChannel->bend = D_8016F3D4_sndSeqData[sp->pos + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370_sndVoices[i];
        if (e->midiCh == (sp->status & 0xF) && e->bank == sp->bank &&
            e->seq == seq && e->active == 1) {
            ret = Snd_CalcPitch_80124248((u8)e->root, (u8)e->note, (s8)e->fine,
                                D_80170F4C_sndChannel->bend, (u8)e->bendRange);
            q = D_8016F3F4_spuRegs->voice;
            q += i;
            q->pitch = ret;
            e->bend = D_8016F3D4_sndSeqData[sp->pos + 1];
        }
    }

    sp->pos += 2;
}
