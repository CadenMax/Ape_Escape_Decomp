#include "ctx.h"
#include "sound.h"

typedef struct Unk80170F4C {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 unk0A;
} Unk80170F4C;

typedef struct Unk8016F3F4 {
    /* 0x00 */ u8  pad00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8  pad06[0x10 - 0x06];
} Unk8016F3F4;

extern SndVoice D_8016E370_sndVoices[];
extern SndSeq D_8016F3F8_sndSeqs[];
extern Unk80170F4C *D_80170F4C_sndChannel;
extern Unk8016F3F4 *D_8016F3F4_spuRegs;
extern u8 *D_8016F3D4_sndSeqData;

extern s16 Snd_CalcPitch_80124248(u8, u8, s8, u8, s32);

void Snd_EvPitchBend_80125CE8(u8 arg0) {
    SndSeq *sp;
    SndVoice *e;
    Unk8016F3F4 *q;
    s16 ret;
    u8 i;

    sp = D_8016F3F8_sndSeqs;
    sp += arg0;
    D_80170F4C_sndChannel->unk0A = D_8016F3D4_sndSeqData[sp->pos + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370_sndVoices[i];
        if (e->midiCh == (sp->status & 0xF) && e->bank == sp->bank &&
            e->seq == arg0 && e->active == 1) {
            ret = Snd_CalcPitch_80124248((u8)e->root, (u8)e->note, (s8)e->fine,
                                D_80170F4C_sndChannel->unk0A, (u8)e->bendRange);
            q = D_8016F3F4_spuRegs;
            q += i;
            q->unk04 = ret;
            e->bend = D_8016F3D4_sndSeqData[sp->pos + 1];
        }
    }
    sp->pos += 2;
}
