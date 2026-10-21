#include "ctx.h"
#include "sound.h"

extern SndCtl D_800F7680_sndCtl;
extern s16 Snd_MaxVolume_800A1254(s16, s16);

void Snd_SetReverbDepth_800A21D4(s16 depthL, s16 depthR) {
    SpuRegs *spu;
    s16 left;
    s16 right;

    spu = (SpuRegs *)0x1F801C00;

    if (D_800F7680_sndCtl.reverbType != 0) {
        if (depthL < 0x80) {
            if (depthR < 0x80) {
                left = depthL << 8;
                right = depthR << 8;

                if (D_800F7680_sndCtl.mono != 0) {
                    right = Snd_MaxVolume_800A1254(depthL << 8, depthR << 8);
                    left = right;
                }

                spu->reverbVolL = left;
                spu->reverbVolR = right;
            }
        }
    }
}
