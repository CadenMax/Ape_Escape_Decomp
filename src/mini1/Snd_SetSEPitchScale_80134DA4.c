#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern s32 Snd_WaitTickIdle_80132B44(s16 arg0);

void Snd_SetSEPitchScale_80134DA4(s16 arg0, s32 arg1) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p += arg0;
    if (Snd_WaitTickIdle_80132B44(arg0) == 0) {
        p->pitchScale = arg1 & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
