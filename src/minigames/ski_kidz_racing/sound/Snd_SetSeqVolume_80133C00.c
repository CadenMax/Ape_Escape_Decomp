#include "ctx.h"
#include "sound.h"

typedef struct StructB {
    u8 masterVol;                       // sequence master volume (data +0)
    u8 pad1[0xF];
    SndChannel channels[1];             // the 16 channel records (data +0x10)
} StructB;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern StructB *D_80180708_sndCurData;
extern SndChannel *D_8018070C_sndChannel;

extern void Snd_UpdateVoiceVolume_801320C0(u8);
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s16 Snd_SetSeqVolume_80133C00(s16 seq, s16 vol) {
    SndSeq *a;
    SndVoice *c;
    s16 i;
    s16 ret;

    a = D_8017EBB8_sndSeqs;

    if (seq < 0x18 && vol < 0x80) {
        a += seq;
        if (a->loaded != 0) {
            D_80180708_sndCurData = (StructB *)a->data;
            ret = D_80180708_sndCurData->masterVol;
            D_80180708_sndCurData->masterVol = vol;
            D_8018070C_sndChannel = (SndChannel *)(a->data + 0x10);

            for (i = 0; i < 0x10; i++) {
                D_8018070C_sndChannel->outVol = (D_8018070C_sndChannel->volume * vol) >> 7;
                D_8018070C_sndChannel++;
            }

            for (i = 0; i < 0x18; i++) {
                c = &D_8017DB30_sndVoices[i];
                if (c->active == 1 && c->bank == a->bank && c->isSE == 0 && c->seq == seq) {
                    Snd_UpdateVoiceVolume_801320C0(i);
                }
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }

    return ret;
}

s16 func_80133DAC(s16 seq, u16 ch, s16 target, s16 frames) {
    SndSeq *a;
    s16 ret;

    a = D_8017EBB8_sndSeqs;
    a += seq;
    if (a->loaded != 0) {
        ret = Snd_StartFade_80132574(seq, frames, ch, target);
    } else {
        ret = -1;
    }

    return ret;
}
