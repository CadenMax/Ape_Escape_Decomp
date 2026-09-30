#include "ctx.h"
#include "sound.h"

typedef struct Unk8018070C {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 unk0A;
} Unk8018070C;

typedef struct Unk8017EBB4 {
    /* 0x00 */ u8  pad00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8  pad06[0x10 - 0x06];
} Unk8017EBB4;

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern Unk8018070C *D_8018070C_sndChannel;
extern Unk8017EBB4 *D_8017EBB4_spuRegs;
extern u8 *D_8017EB94_sndSeqData;

extern s16 Snd_CalcPitch_8012FD68(u8, u8, s8, u8, s32);

void Snd_EvPitchBend_80131808(u8 arg0) {
    SndSeq *sp;
    SndVoice *e;
    Unk8017EBB4 *q;
    s16 ret;
    u8 i;

    sp = D_8017EBB8_sndSeqs;
    sp += arg0;
    D_8018070C_sndChannel->unk0A = D_8017EB94_sndSeqData[sp->pos + 1];

    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30_sndVoices[i];
        if (e->midiCh == (sp->status & 0xF) && e->bank == sp->bank &&
            e->seq == arg0 && e->active == 1) {
            ret = Snd_CalcPitch_8012FD68((u8)e->root, (u8)e->note, (s8)e->fine,
                                D_8018070C_sndChannel->unk0A, (u8)e->bendRange);
            q = D_8017EBB4_spuRegs;
            q += i;
            q->unk04 = ret;
            e->bend = D_8017EB94_sndSeqData[sp->pos + 1];
        }
    }
    sp->pos += 2;
}
