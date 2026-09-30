#include "ctx.h"
#include "sound.h"

typedef struct StructQ {
    s16 unk00;
    s16 unk02;
    u8 pad04[0x10 - 0x04];
} StructQ;

typedef struct StructR {
    u8 pad00[0x03];
    u8 unk03;
    u8 pad04[0x0E - 0x04];
    s8 unk0E;
} StructR;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern StructQ *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;
extern StructR *D_800B4EA0_sndChannel;
extern u8 *D_800B4EA4;
extern u8 *D_800E1914_sndSeqData;

extern s32 Snd_CalcPan_8009E864(s32, s32);
extern u16 Snd_CalcNoteVolume_8009E794(s32, s32, s32);

void Snd_CtlVolume_8009F2F8(u8 seq) {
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
                e->volSlideOn = u;
                e->volSlideTarget = D_800E1914_sndSeqData[p->pos + 3];
                e->volSlideFrom = e->volVel;
                e->volSlideLeft = ((D_800E1914_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
                e->volSlideLen = ((D_800E1914_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_800B4EA0_sndChannel->unk03 = D_800E1914_sndSeqData[p->pos + 2];
        D_800B4EA0_sndChannel->unk0E = (*D_800B4EA4 * D_800B4EA0_sndChannel->unk03) >> 7;
        for (i = 0; (u16)i < 0x18; i++) {
            f = &D_800E08B0_sndVoices[(u16)i];
            t = f->active;
            if (t == 1 && f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->released != t && f->seq == seq) {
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
