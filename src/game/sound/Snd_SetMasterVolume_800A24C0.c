#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_800E1934_spuRegs;

void Snd_SetMasterVolume_800A24C0(s32 left, s32 right) {
    s32 volL;
    s16 volR;

    if (left & 0x80) {
        volL = (left << 7) + 0x7FFF;
    } else {
        volL = left << 7;
    }

    if (right & 0x80) {
        volR = (right << 7) + 0x7FFF;
    } else {
        volR = right << 7;
    }

    D_800E1934_spuRegs->mainVolL = volL;
    D_800E1934_spuRegs->mainVolR = volR;
}
