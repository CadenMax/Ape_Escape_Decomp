#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00_sndCtl;
extern s16 Snd_MaxVolume_80126E00(s16, s16);

void Snd_SetReverbDepth_80127DAC(s16 left, s16 right) {
    volatile SpuRegs *spu = (volatile SpuRegs *)0x1F801C00;
    s16 l;
    s16 r;

    if (D_80170F00_sndCtl.reverbType != 0 && left < 0x80 && right < 0x80) {
        l = left << 8;
        r = right << 8;

        if (D_80170F00_sndCtl.mono != 0) {
            r = Snd_MaxVolume_80126E00((s16)(left << 8), (s16)(right << 8));
            l = r;
        }

        spu->reverbVolL = l;
        spu->reverbVolR = r;
    }
}
