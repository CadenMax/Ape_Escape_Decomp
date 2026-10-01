#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_80180708_sndCurData;

extern void Snd_SetSeqVolume_80133C00(s32, s32);
extern void Snd_PlaySeq_801342A0(s32);
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s32 Snd_FadeInSeq_80134600(s16 seq, s16 frames, s16 target) {
    s32 idx;
    SndSeq *p;
    u8 *ptr;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
    idx = seq;
    p = &p[idx];
    ptr = p->data;
    D_80180708_sndCurData = ptr;
    if (frames < 0x100) {
        if (target < 0x80) {
            if (p->playing != 0) {
                if (p->playing != 1) {
                    ret = -1;
                    goto done;
                }
                if (*ptr >= target) {
                    ret = -1;
                    goto done;
                }
                p->fadeStop = 0;
            } else {
                Snd_SetSeqVolume_80133C00(idx, 0);
                Snd_PlaySeq_801342A0(idx);
                p->fadeStop = 0;
            }
            ret = Snd_StartFade_80132574(seq, frames, 0xFFFF, target);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
