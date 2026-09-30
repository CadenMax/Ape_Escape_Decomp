#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

void Snd_SetKeyOffBit_8009E5B8(u32 arg0, u32 arg1) {
    SndSeq *p;
    u32 idx;

    p = D_800F5B80_sndSeqs;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->keyOffLo |= 1 << idx;
        return;
    }
    p->keyOffHi |= 1 << (idx - 0x10);
}
