#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00_sndCtl;

void Snd_SetNoiseBit_80124144(s32 arg0, u32 voice) {
    SndCtl *p;
    u32 idx;

    p = &D_80170F00_sndCtl;
    idx = voice & 0xFF;
    if (idx < 0x10U) {
        p->noiseOnLo |= 1 << idx;
        return;
    }
    p->noiseOnHi |= 1 << (idx - 0x10);
}
