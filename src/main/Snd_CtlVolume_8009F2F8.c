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

extern SndSeq D_800F5B80[];
extern SndVoice D_800E08B0[];
extern StructQ *D_800E1934;
extern SndCtl D_800F7680;
extern StructR *D_800B4EA0;
extern u8 *D_800B4EA4;
extern u8 *D_800E1914;

extern s32 Snd_CalcPan_8009E864(s32, s32);
extern u16 Snd_CalcNoteVolume_8009E794(s32, s32, s32);

void Snd_CtlVolume_8009F2F8(u8 arg0) {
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
                e->volSlideOn = u;
                e->volSlideTarget = D_800E1914[p->pos + 3];
                e->volSlideFrom = e->volVel;
                e->volSlideLeft = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
                e->volSlideLen = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
            }
        }
        p->pos += 6;
    } else {
        D_800B4EA0->unk03 = D_800E1914[p->pos + 2];
        D_800B4EA0->unk0E = (*D_800B4EA4 * D_800B4EA0->unk03) >> 7;
        for (i = 0; (u16)i < 0x18; i++) {
            f = &D_800E08B0[(u16)i];
            t = f->active;
            if (t == 1 && f->midiCh == (p->status & 0xF) && f->bank == p->bank &&
                f->released != t && f->seq == arg0) {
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
