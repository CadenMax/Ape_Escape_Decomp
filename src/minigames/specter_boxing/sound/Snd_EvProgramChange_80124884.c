#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_8016F3D4_sndSeqData;
extern SndChannel *D_80170F4C_sndChannel;

void Snd_EvProgramChange_80124884(u8 seq) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    if (p->sePlaying == 0) {
        D_80170F4C_sndChannel->program = D_8016F3D4_sndSeqData[p->pos + 1];
        D_80170F4C_sndChannel->bend = 0x40;
        D_80170F4C_sndChannel->damper = 0x40;
    }

    p->pos = p->pos + 2;
}
