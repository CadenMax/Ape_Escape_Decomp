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
    if (frames < 0x100) {
        if (target < 0x80) {
            if (p->playing == 0) {
                ret = -1;
                goto done;
            }
            if (target == 0) {
                p->fadeStop = 1;
            }
            ret = Snd_StartFade_80132574(seq, frames, 0xFFFF, target);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
