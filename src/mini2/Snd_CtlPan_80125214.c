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

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern u8 *D_8016F3D4_sndSeqData;
extern SndCtl D_80170F00_sndCtl;
extern StructH *D_80170F4C_sndChannel;
extern StructQ *D_8016F3F4_spuRegs;

extern s32 Snd_CalcPan_80124438(s32, s32);
extern s16 Snd_CalcNoteVolume_80124368(s32, s32, s32);

void Snd_CtlPan_80125214(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *f;
    StructQ *q;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;
    s16 r;

    p = D_8016F3F8_sndSeqs;
    p += arg0;
    g = &D_80170F00_sndCtl;
    if (p->sePlaying != 0) {
        for (i = 0; (u8)i < 0x18; i++) {
            e = &D_8016E370_sndVoices[(u8)i];
            t = e->active;
            if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
                e->tag == D_8016F3D4_sndSeqData[p->pos + 4] &&
                e->note == D_8016F3D4_sndSeqData[p->pos + 5] && e->seq == arg0) {
                e->panSlideOn = u;
                e->panSlideTarget = D_8016F3D4_sndSeqData[p->pos + 3];
                e->panSlideFrom = e->pan;
                e->panSlideLeft = ((D_8016F3D4_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
                e->panSlideLen = ((D_8016F3D4_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_80170F4C_sndChannel->unk04 = D_8016F3D4_sndSeqData[p->pos + 2];
        for (i = 0; (u8)i < 0x18; i++) {
            f = &D_8016E370_sndVoices[(u8)i];
            if (f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->seq == arg0 && f->released != 1 && f->active == 1) {
                f->pan = D_8016F3D4_sndSeqData[p->pos + 2];
                p->data2 = (u8)f->volVel;
                r = Snd_CalcNoteVolume_80124368(arg0, Snd_CalcPan_80124438(0, (u8)f->tone) & 0xFF, 0);
                q = D_8016F3F4_spuRegs;
                q += (u8)i;
                q->unk00 = r;
                r = Snd_CalcNoteVolume_80124368(arg0, Snd_CalcPan_80124438(0, (u8)f->tone) & 0xFF, 1);
                q = D_8016F3F4_spuRegs;
                q += (u8)i;
                q->unk02 = r;
            }
        }
        p->pos += 3;
    }
}
