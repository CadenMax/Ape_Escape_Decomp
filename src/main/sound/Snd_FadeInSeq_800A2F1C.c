#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800B4EA4_sndCurData;

extern void Snd_SetSeqVolume_800A2508(s32, s32);
extern void Snd_PlaySeq_800A2BAC(s32);
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s32 Snd_FadeInSeq_800A2F1C(s16 seq, s16 frames, s16 target) {
    s32 idx;
    SndSeq *p;
    u8 *ptr;
    s16 ret;

    p = D_800F5B80_sndSeqs;
    idx = seq;
    p = &p[idx];
    ptr = p->data;
    D_800B4EA4_sndCurData = ptr;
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
                Snd_SetSeqVolume_800A2508(idx, 0);
                Snd_PlaySeq_800A2BAC(idx);
                p->fadeStop = 0;
            }
            ret = Snd_StartFade_800A0E90(seq, frames, 0xFFFF, target);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
