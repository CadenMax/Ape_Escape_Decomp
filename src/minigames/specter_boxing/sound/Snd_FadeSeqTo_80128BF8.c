#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s16 Snd_StartFade_80126A54(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_80128BF8(s16 seq, s16 time, s16 vol) {
    SndSeq *p;
    s16 ret;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    if (time < 0x100 && vol < 0x80 && p->playing != 0) {
        if (vol == 0) {
            p->fadeStop = 1;
        }

        ret = Snd_StartFade_80126A54(seq, time, 0xFFFF, vol);
    } else {
        ret = -1;
    }

    return ret;
}
