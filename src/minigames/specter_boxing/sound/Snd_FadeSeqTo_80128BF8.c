#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s16 Snd_StartFade_80126A54(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_80128BF8(s16 seq, s16 time, s16 vol) {
    SndSeq *p;
    s16 ret;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    if (time < 0x100) {
        if (vol < 0x80) {
            if (p->playing == 0) {
                ret = -1;
                goto done;
            }
            if (vol == 0) {
                p->fadeStop = 1;
            }
            ret = Snd_StartFade_80126A54(seq, time, 0xFFFF, vol);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
