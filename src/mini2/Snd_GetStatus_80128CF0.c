#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8[];
extern SndCtl D_80170F00;

s16 Snd_GetStatus_80128CF0(s16 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_8016F3F8;
    p = &p[ch];
    r = p->playing;
    u = r;
    u |= p->paused << 1;
    r = u;
    ctrl = &D_80170F00;
    if (p->fading) {
        t = u;
        if (p->fadeStop == 0) {
            t |= 4;
        }
        r = t | (p->fadeStop << 3);
    }
    return r | (ctrl->fadeIn << 4) | (ctrl->fadeOut << 5);
}
