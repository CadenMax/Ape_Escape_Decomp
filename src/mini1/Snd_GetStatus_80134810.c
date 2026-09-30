#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern SndCtl D_801806C0;

s16 Snd_GetStatus_80134810(s16 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_8017EBB8;
    p = &p[ch];
    r = p->playing;
    u = r;
    u |= p->paused << 1;
    r = u;
    ctrl = &D_801806C0;
    if (p->fading) {
        t = u;
        if (p->fadeStop == 0) {
            t |= 4;
        }
        r = t | (p->fadeStop << 3);
    }
    return r | (ctrl->fadeIn << 4) | (ctrl->fadeOut << 5);
}
