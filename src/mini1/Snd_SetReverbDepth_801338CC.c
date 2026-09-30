#include "ctx.h"
#include "sound.h"

typedef struct SpuRegs {
    u8 pad0[0x184];
    s16 mvolL;
    s16 mvolR;
} SpuRegs;

extern SndCtl D_801806C0_sndCtl;
extern s16 Snd_MonoMix_80132920(s16 arg0, s16 arg1);

void Snd_SetReverbDepth_801338CC(s16 depthL, s16 depthR) {
    SpuRegs *spu = (SpuRegs *)0x1F801C00;
    s16 l;
    s16 r;

    if (D_801806C0_sndCtl.reverbType != 0 && depthL < 0x80 && depthR < 0x80) {
        l = depthL << 8;
        r = depthR << 8;
        if (D_801806C0_sndCtl.mono != 0) {
            r = Snd_MonoMix_80132920(l, r);
            l = r;
        }
        spu->mvolL = l;
        spu->mvolR = r;
    }
}
