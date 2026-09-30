#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];

void Snd_EvEndOfTrack_80124760(u8 arg0) {
    SndSeq *p;
    s16 i;

    p = D_8016F3F8_sndSeqs;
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
        if (D_8016E370_sndVoices[i].seq == arg0) {
            if (D_8016E370_sndVoices[i].isSE == 0) {
                D_8016E370_sndVoices[i].vibOn = 0;
                D_8016E370_sndVoices[i].bend = 0x40;
            }
        }
    }
    p->runStatus = p->status;
}
