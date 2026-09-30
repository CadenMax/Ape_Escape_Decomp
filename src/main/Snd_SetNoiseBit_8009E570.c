#include "ctx.h"
#include "sound.h"

extern SndCtl D_800F7680_sndCtl;

void Snd_SetNoiseBit_8009E570(s32 arg0, u32 arg1) {
    SndCtl *p;
    u32 idx;

    p = &D_800F7680_sndCtl;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->noiseOnLo |= 1 << idx;
        return;
    }
    p->noiseOnHi |= 1 << (idx - 0x10);
}
