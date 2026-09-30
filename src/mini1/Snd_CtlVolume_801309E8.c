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

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern StructQ *D_8017EBB4_spuRegs;
extern SndCtl D_801806C0_sndCtl;
extern StructR *D_8018070C_sndChannel;
extern u8 *D_80180708;
extern u8 *D_8017EB94_sndSeqData;

extern s32 Snd_CalcPan_8012FF58(s32, s32);
extern s16 Snd_CalcNoteVolume_8012FE88(s32, s32, s32);

void Snd_CtlVolume_801309E8(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *f;
    StructQ *q;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;
    s16 r;

    p = D_8017EBB8_sndSeqs;
    p += arg0;
    g = &D_801806C0_sndCtl;
    if (p->sePlaying != 0) {
        for (i = 0; (u8)i < 0x18; i++) {
            e = &D_8017DB30_sndVoices[(u8)i];
            t = e->active;
            if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
                e->tag == D_8017EB94_sndSeqData[p->pos + 4] &&
                e->note == D_8017EB94_sndSeqData[p->pos + 5] && e->seq == arg0) {
                e->volSlideOn = u;
                e->volSlideTarget = D_8017EB94_sndSeqData[p->pos + 3];
                e->volSlideFrom = e->volVel;
                e->volSlideLeft = ((D_8017EB94_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
                e->volSlideLen = ((D_8017EB94_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_8018070C_sndChannel->unk03 = D_8017EB94_sndSeqData[p->pos + 2];
        D_8018070C_sndChannel->unk0E = (*D_80180708 * D_8018070C_sndChannel->unk03) >> 7;
        for (i = 0; (u8)i < 0x18; i++) {
            f = &D_8017DB30_sndVoices[(u8)i];
            t = f->active;
            if (t == 1 && f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->released != t && f->seq == arg0) {
                p->data2 = (u8)f->volVel;
                r = Snd_CalcNoteVolume_8012FE88(arg0, Snd_CalcPan_8012FF58(0, (u8)f->tone) & 0xFF, 0);
                q = D_8017EBB4_spuRegs;
                q += (u8)i;
                q->unk00 = r;
                r = Snd_CalcNoteVolume_8012FE88(arg0, Snd_CalcPan_8012FF58(0, (u8)f->tone) & 0xFF, 1);
                q = D_8017EBB4_spuRegs;
                q += (u8)i;
                q->unk02 = r;
            }
        }
        p->pos += 3;
    }
}
