#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;

s16 Snd_GetStatus_80134810(s16 seq) {
    SndSeq *p;
    SndCtl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    r = p->playing;
    u = r;
    u |= p->paused << 1;
    r = u;
    ctrl = &D_801806C0_sndCtl;

    if (p->fading) {
        t = u;

        if (p->fadeStop == 0) {
            t |= 4;
        }

        r = t | (p->fadeStop << 3);
    }

    return r | (ctrl->fadeIn << 4) | (ctrl->fadeOut << 5);
}
