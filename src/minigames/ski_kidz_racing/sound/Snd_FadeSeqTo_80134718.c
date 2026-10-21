#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_80134718(s16 seq, s16 frames, s16 target) {
    SndSeq *p;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    if (frames < 0x100 && target < 0x80 && p->playing != 0) {
        if (target == 0) {
            p->fadeStop = 1;
        }

        ret = Snd_StartFade_80132574(seq, frames, 0xFFFF, target);
    } else {
        ret = -1;
    }

    return ret;
}
