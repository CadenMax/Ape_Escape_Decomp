#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];
extern SndCtl D_800F7680;

s16 Snd_GetStatus_800A312C(s16 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_800F5B80;
    p = &p[ch];
    r = p->playing;
    u = r;
    u |= p->paused << 1;
    r = u;
    ctrl = &D_800F7680;
    if (p->fading) {
        t = u;
        if (p->fadeStop == 0) {
            t |= 4;
        }
        r = t | (p->fadeStop << 3);
    }
    return r | (ctrl->fadeIn << 4) | (ctrl->fadeOut << 5);
}
