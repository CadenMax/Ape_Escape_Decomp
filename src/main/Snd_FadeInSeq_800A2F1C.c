#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800B4EA4;

extern void Snd_SetSeqVolume_800A2508(s32, s32);
extern void Snd_PlaySeq_800A2BAC(s32);
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s32 Snd_FadeInSeq_800A2F1C(s16 arg0, s16 arg1, s16 arg2) {
    s32 idx;
    SndSeq *p;
    u8 *ptr;
    s16 ret;

    p = D_800F5B80_sndSeqs;
    idx = arg0;
    p = &p[idx];
    ptr = p->data;
    D_800B4EA4 = ptr;
    if (arg1 < 0x100) {
        if (arg2 < 0x80) {
            if (p->playing != 0) {
                if (p->playing != 1) {
                    ret = -1;
                    goto done;
                }
                if (*ptr >= arg2) {
                    ret = -1;
                    goto done;
                }
                p->fadeStop = 0;
            } else {
                Snd_SetSeqVolume_800A2508(idx, 0);
                Snd_PlaySeq_800A2BAC(idx);
                p->fadeStop = 0;
            }
            ret = Snd_StartFade_800A0E90(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
