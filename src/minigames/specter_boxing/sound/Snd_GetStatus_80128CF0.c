#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndCtl D_80170F00_sndCtl;

s16 Snd_GetStatus_80128CF0(s16 seq) {
    SndSeq *p;
    SndCtl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    r = p->playing;
    u = r;
    u |= p->paused << 1;
    r = u;
    ctrl = &D_80170F00_sndCtl;

    if (p->fading) {
        t = u;

        if (p->fadeStop == 0) {
            t |= 4;
        }

        r = t | (p->fadeStop << 3);
    }

    return r | (ctrl->fadeIn << 4) | (ctrl->fadeOut << 5);
}
