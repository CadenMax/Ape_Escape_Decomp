#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_8017EB94_sndSeqData;
extern SndChannel *D_8018070C_sndChannel;

void Snd_EvProgramChange_801303A4(u8 seq) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    if (p->sePlaying == 0) {
        D_8018070C_sndChannel->program = D_8017EB94_sndSeqData[p->pos + 1];
        D_8018070C_sndChannel->bend = 0x40;
        D_8018070C_sndChannel->damper = 0x40;
    }

    p->pos = p->pos + 2;
}
