#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];
extern SndVoice D_800E08B0[];
extern SndCtl D_800F7680;
extern u8 *D_800E1914;

void Snd_CtlPortamento_8009F140(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;

    p = D_800F5B80;
    g = &D_800F7680;
    p += arg0;
    for (i = 0; (u16)i < 0x18; i++) {
        e = &D_800E08B0[(u16)i];
        t = e->active;
        if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
            e->tag == D_800E1914[p->pos + 4] &&
            e->note == D_800E1914[p->pos + 5] && e->seq == arg0) {
            if (e->portaLeft != 0) {
                e->pitchNote = p->portaNote;
            }
            e->portaOn = u;
            e->portaAmount = D_800E1914[p->pos + 3];
            e->portaLeft = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
            e->portaLen = ((D_800E1914[p->pos + 2] << 2) * g->rate) / 60;
        }
    }
    p->pos += 6;
}
