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

extern SndSeq D_800F5B80[];
extern SndVoice D_800E08B0[];
extern u8 *D_800E1914;
extern SndCtl D_800F7680;
extern StructH *D_800B4EA0;
extern StructQ *D_800E1934;

extern s32 Snd_CalcPan_8009E864(s32, s32);
extern u16 Snd_CalcNoteVolume_8009E794(s32, s32, s32);

void Snd_CtlPan_8009F648(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *f;
    StructQ *q;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;
    s16 r;

    p = D_800F5B80;
    p += arg0;
    g = &D_800F7680;
    if (p->sePlaying != 0) {
        for (i = 0; (u16)i < 0x18; i++) {
            e = &D_800E08B0[(u16)i];
            t = e->active;
            if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
                e->tag == D_800E1914[p->pos + 4] &&
                e->note == D_800E1914[p->pos + 5] && e->seq == arg0) {
                e->panSlideOn = u;
                e->panSlideTarget = D_800E1914[p->pos + 3];
                e->panSlideFrom = e->pan;
                e->panSlideLeft = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
                e->panSlideLen = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_800B4EA0->unk04 = D_800E1914[p->pos + 2];
        for (i = 0; (u16)i < 0x18; i++) {
            f = &D_800E08B0[(u16)i];
            if (f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->seq == arg0 && f->released != 1 && f->active == 1) {
                f->pan = D_800E1914[p->pos + 2];
                p->data2 = (u8)f->volVel;
                r = Snd_CalcNoteVolume_8009E794(arg0, Snd_CalcPan_8009E864(0, (u8)f->tone) & 0xFF, 0);
                q = D_800E1934;
                q += (u16)i;
                q->unk00 = r;
                r = Snd_CalcNoteVolume_8009E794(arg0, Snd_CalcPan_8009E864(0, (u8)f->tone) & 0xFF, 1);
                q = D_800E1934;
                q += (u16)i;
                q->unk02 = r;
            }
        }
        p->pos += 3;
    }
}
