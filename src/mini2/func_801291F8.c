#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s32 Snd_WaitTickIdle_80127024(s16 arg0);
extern s16 Snd_ClampVolume_80126E28(s32 arg0, s16 arg1);

// Sound driver: sets per-sequence left/right volume scale (volScaleL/R, clamped by Snd_ClampVolume) once the tick is idle. The same file sets pitch scale at 0x80129284. MINI1 twin func_80134D18 (0.74). Main twin func_800A3650 is unnamed. Boxing drives the crowd-noise loops through it.
void func_801291F8(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p += arg0;
    if (Snd_WaitTickIdle_80127024(arg0) == 0) {
        p->volScaleL = Snd_ClampVolume_80126E28(0x1000, arg1);
        p->volScaleR = Snd_ClampVolume_80126E28(0x1000, arg2);
        p->volScaleOn = 1;
    }
}

void func_80129284(s16 arg0, s32 arg1) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p += arg0;
    if (Snd_WaitTickIdle_80127024(arg0) == 0) {
        p->pitchScale = arg1 & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
