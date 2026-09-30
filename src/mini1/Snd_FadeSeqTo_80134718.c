#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_80134718(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    if (arg1 < 0x100) {
        if (arg2 < 0x80) {
            if (p->playing == 0) {
                ret = -1;
                goto done;
            }
            if (arg2 == 0) {
                p->fadeStop = 1;
            }
            ret = Snd_StartFade_80132574(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
