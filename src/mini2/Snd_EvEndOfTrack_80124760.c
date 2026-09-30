#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8[];
extern SndVoice D_8016E370[];

void Snd_EvEndOfTrack_80124760(u8 arg0) {
    SndSeq *p;
    s16 i;

    p = D_8016F3F8;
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
        if (D_8016E370[i].seq == arg0) {
            if (D_8016E370[i].isSE == 0) {
                D_8016E370[i].vibOn = 0;
                D_8016E370[i].bend = 0x40;
            }
        }
    }
    p->runStatus = p->status;
}
