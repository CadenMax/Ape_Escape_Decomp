#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];

void Snd_SetKeyOffBit_8012FCAC(u32 seq, u32 voice) {
    SndSeq *p;
    u32 idx;

    p = D_8017EBB8_sndSeqs;
    p += seq & 0xFF;
    idx = voice & 0xFF;
    if (idx < 0x10U) {
        p->keyOffLo |= 1 << idx;
        return;
    }

    p->keyOffHi |= 1 << (idx - 0x10);
}
