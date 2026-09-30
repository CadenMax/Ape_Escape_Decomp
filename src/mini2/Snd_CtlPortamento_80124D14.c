#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern u8 *D_8016F3D4_sndSeqData;

void Snd_CtlPortamento_80124D14(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndCtl *g;
    s32 i;
    u16 t;
    u16 u;

    p = D_8016F3F8_sndSeqs;
    g = &D_80170F00_sndCtl;
    p += arg0;
    for (i = 0; (u8)i < 0x18; i++) {
        e = &D_8016E370_sndVoices[(u8)i];
        t = e->active;
        if (t == 1 && (u = e->isSE) == t && e->bank == p->bank &&
            e->tag == D_8016F3D4_sndSeqData[p->pos + 4] &&
            e->note == D_8016F3D4_sndSeqData[p->pos + 5] && e->seq == arg0) {
            if (e->portaLeft != 0) {
                e->pitchNote = p->portaNote;
            }
            e->portaOn = u;
            e->portaAmount = D_8016F3D4_sndSeqData[p->pos + 3];
            e->portaLeft = ((D_8016F3D4_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
            e->portaLen = ((D_8016F3D4_sndSeqData[p->pos + 2] << 2) * g->rate) / 60;
        }
    }
    p->pos += 6;
}
