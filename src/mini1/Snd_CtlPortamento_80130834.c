#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern SndCtl D_801806C0_sndCtl;
extern u8 *D_8017EB94_sndSeqData;

void Snd_CtlPortamento_80130834(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;

    p = D_8017EBB8_sndSeqs;
    g = &D_801806C0_sndCtl;
    p += arg0;
    for (i = 0; (u8)i < 0x18; i++) {
        e = &D_8017DB30_sndVoices[(u8)i];
        t = e->active;
        if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
            e->tag == D_8017EB94_sndSeqData[p->pos + 4] &&
            e->note == D_8017EB94_sndSeqData[p->pos + 5] && e->seq == arg0) {
            if (e->portaLeft != 0) {
                e->pitchNote = p->portaNote;
            }
            e->portaOn = u;
            e->portaAmount = D_8017EB94_sndSeqData[p->pos + 3];
            e->portaLeft = ((D_8017EB94_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            e->portaLen = ((D_8017EB94_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
        }
    }
    p->pos += 6;
}

