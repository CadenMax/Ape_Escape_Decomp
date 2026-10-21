#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s32 D_800E1914_sndSeqData;
extern SndChannel *D_800B4EA0_sndChannel;

void Snd_EvProgramChange_8009ECB0(u8 seq) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    if (p->sePlaying == 0) {
        D_800B4EA0_sndChannel->program = ((u8 *)p->pos + D_800E1914_sndSeqData)[1];
        D_800B4EA0_sndChannel->bend = 0x40;
        D_800B4EA0_sndChannel->damper = 0x40;
    }

    p->pos = p->pos + 2;
}
