#include "ctx.h"
#include "sound.h"

extern u16 D_800F76B2_sndMono;
extern SpuRegs *D_800E1934_spuRegs;
extern s16 Snd_MaxVolume_800A1254(s16, s16);

void Snd_SetCDVolume_800A2AF4(s16 left, s16 right) {
    s16 volL;
    s16 volR;

    volL = left << 8;
    volR = right << 8;

    if (D_800F76B2_sndMono != 0) {
        volR = Snd_MaxVolume_800A1254((s8) left << 8, (s8) right << 8);
        volL = volR;
    }

    D_800E1934_spuRegs->cdVolL = volL;
    D_800E1934_spuRegs->cdVolR = volR;
}
