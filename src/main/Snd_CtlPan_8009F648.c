#include "ctx.h"
#include "sound.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u8 pad04[0xC];
} StructQ;

typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ u8 unk04;
} StructH;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern u8 *D_800E1914_sndSeqData;
extern SndCtl D_800F7680_sndCtl;
extern StructH *D_800B4EA0_sndChannel;
extern StructQ *D_800E1934_spuRegs;

extern s32 Snd_CalcPan_8009E864(s32, s32);
extern u16 Snd_CalcNoteVolume_8009E794(s32, s32, s32);

void Snd_CtlPan_8009F648(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *f;
    StructQ *q;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;
    s16 vol;

    p = D_800F5B80_sndSeqs;
    p += seq;
    g = &D_800F7680_sndCtl;
    if (p->sePlaying != 0) {
        for (i = 0; (u16)i < 0x18; i++) {
            e = &D_800E08B0_sndVoices[(u16)i];
            t = e->active;
            if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
                e->tag == D_800E1914_sndSeqData[p->pos + 4] &&
                e->note == D_800E1914_sndSeqData[p->pos + 5] && e->seq == seq) {
                e->panSlideOn = u;
                e->panSlideTarget = D_800E1914_sndSeqData[p->pos + 3];
                e->panSlideFrom = e->pan;
                e->panSlideLeft = ((D_800E1914_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
                e->panSlideLen = ((D_800E1914_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_800B4EA0_sndChannel->unk04 = D_800E1914_sndSeqData[p->pos + 2];
        for (i = 0; (u16)i < 0x18; i++) {
            f = &D_800E08B0_sndVoices[(u16)i];
            if (f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->seq == seq && f->released != 1 && f->active == 1) {
                f->pan = D_800E1914_sndSeqData[p->pos + 2];
                p->data2 = (u8)f->volVel;
                vol = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(0, (u8)f->tone) & 0xFF, 0);
                q = D_800E1934_spuRegs;
                q += (u16)i;
                q->unk00 = vol;
                vol = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(0, (u8)f->tone) & 0xFF, 1);
                q = D_800E1934_spuRegs;
                q += (u16)i;
                q->unk02 = vol;
            }
        }
        p->pos += 3;
    }
}
