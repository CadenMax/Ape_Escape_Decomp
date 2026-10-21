#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndCtl D_800F7680_sndCtl;
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_800A3034(s16 seq, s16 frames, s16 target) {
    SndSeq *p;
    s16 ret;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    if (frames < 0x100 && target < 0x80 && p->playing != 0) {
        if (target == 0) {
            p->fadeStop = 1;
        }

        ret = Snd_StartFade_800A0E90(seq, frames, 0xFFFF, target);
    } else {
        ret = -1;
    }

    return ret;
}
