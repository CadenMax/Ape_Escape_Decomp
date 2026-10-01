#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s32 Snd_WaitTickIdle_80127024(s16 arg0);
extern s16 Snd_ClampVolume_80126E28(s32 arg0, s16 arg1);

// Sound driver: sets per-sequence left/right volume scale (volScaleL/R, clamped by Snd_ClampVolume) once the tick is idle. The same file sets pitch scale at 0x80129284. MINI1 twin Snd_SetSEVolScale_80134D18 (0.74), main twin Snd_SetSEVolScale_800A3650. Boxing drives the crowd-noise loops through it.
void Snd_SetSEVolScale_801291F8(s16 seq, s16 volL, s16 volR) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p += seq;
    if (Snd_WaitTickIdle_80127024(seq) == 0) {
        p->volScaleL = Snd_ClampVolume_80126E28(0x1000, volL);
        p->volScaleR = Snd_ClampVolume_80126E28(0x1000, volR);
        p->volScaleOn = 1;
    }
}

void func_80129284(s16 seq, s32 pitch) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p += seq;
    if (Snd_WaitTickIdle_80127024(seq) == 0) {
        p->pitchScale = pitch & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
