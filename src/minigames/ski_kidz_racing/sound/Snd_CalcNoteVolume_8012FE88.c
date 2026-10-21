#include "ctx.h"
#include "sound.h"

extern SndChannel *D_8018070C_sndChannel;
extern u8 *D_80180700_sndProgram;
extern SndTone *D_80180704_sndTone;
extern u8 *D_8017EBA0_sndVelocityTable;
extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 D_8013FF00_panTable[];

u16 Snd_CalcNoteVolume_8012FE88(u8 seq, u32 pan, u8 side) {
    SndSeq *p;
    SndTone *q;
    s32 tmp;
    s16 val;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    tmp = D_8018070C_sndChannel->outVol * D_80180700_sndProgram[1] * D_8017EBA0_sndVelocityTable[p->data2 + 2];
    q = D_80180704_sndTone;
    tmp = tmp * q->volume;
    val = ((tmp >> 14) * D_8013FF00_panTable[side + ((pan >> 1) & 0x7E)]) >> 7;

    if (q->volMode != 0) {
        val = (val >> 7) | (q->volMode << 8);
    }

    return val;
}
