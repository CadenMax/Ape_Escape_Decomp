#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 unk000[0x184];
    s16 mvolL;
    s16 mvolR;
} SpuRegs;

extern SndCtl D_80170F00_sndCtl;
extern s16 Snd_MonoMix_80126E00(s16, s16);

void Snd_SetReverbDepth_80127DAC(s16 arg0, s16 arg1) {
    volatile SpuRegs *spu = (volatile SpuRegs *)0x1F801C00;
    s16 l;
    s16 r;

    if (D_80170F00_sndCtl.reverbType != 0 && arg0 < 0x80 && arg1 < 0x80) {
        l = arg0 << 8;
        r = arg1 << 8;
        if (D_80170F00_sndCtl.mono != 0) {
            r = Snd_MonoMix_80126E00((s16)(arg0 << 8), (s16)(arg1 << 8));
            l = r;
        }
        spu->mvolL = l;
        spu->mvolR = r;
    }
}
