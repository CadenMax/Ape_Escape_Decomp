#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];

void Snd_EvEndOfTrack_8009EB8C(u8 arg0) {
    SndSeq *p;
    SndVoice *q;
    s16 i;

    p = D_800F5B80_sndSeqs;
    p += arg0;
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
    i = 0;
    do {
        q = &D_800E08B0_sndVoices[i];
        if (q->seq == arg0 && q->isSE == 0) {
            q->vibOn = 0;
            q->bend = 0x40;
        }
        i++;
    } while (i < 0x18);
    p->runStatus = p->status;
}
