#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern SndVoice D_8017DB30[];

void Snd_EvEndOfTrack_80130280(u8 arg0) {
    SndSeq *p;
    SndVoice *q;
    s16 i;

    p = D_8017EBB8;
    p = &p[arg0];
    if (p->sePlaying != 0) {
        p->seDone = 1;
        p->wait = 0;
        p->sePlaying = 0;
        p->pitchScaleOn = 0;
        p->volScaleOn = 0;
        p->seScaled = 0;
        p->seReverb = 0;
    } else {
        p->pos = 0x110;
        p->playing = 0;
    }
    for (i = 0; i < 0x18; i++) {
        q = &D_8017DB30[i];
        if (q->seq == arg0 && q->isSE == 0) {
            q->vibOn = 0;
            q->bend = 0x40;
        }
    }
    p->runStatus = p->status;
}
