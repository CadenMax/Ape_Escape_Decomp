#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_80170F48_sndCurData;

extern void Snd_SetSeqVolume_801280E0(s32, s32);
extern void Snd_PlaySeq_80128780(s32);
extern s16 Snd_StartFade_80126A54(s16, s16, u16, s16);

s32 Snd_FadeInSeq_80128AE0(s16 seq, s16 time, s16 vol) {
    s32 idx;
    SndSeq *p;
    u8 *ptr;
    s16 ret;

    p = D_8016F3F8_sndSeqs;
    idx = seq;
    p = &p[idx];
    ptr = p->data;
    D_80170F48_sndCurData = ptr;
    // every path, -1 included, leaves through the one sign-extending `return ret`;
    // early returns lay the exits out differently -- the gotos are needed for the byte match
    if (time < 0x100) {
        if (vol < 0x80) {
            if (p->playing != 0) {
                if (p->playing != 1) {
                    ret = -1;
                    goto done;
                }

                if (*ptr >= vol) {
                    ret = -1;
                    goto done;
                }

                p->fadeStop = 0;
            } else {
                Snd_SetSeqVolume_801280E0(idx, 0);
                Snd_PlaySeq_80128780(idx);
                p->fadeStop = 0;
            }

            ret = Snd_StartFade_80126A54(seq, time, 0xFFFF, vol);
            goto done;
        }
    }

    ret = -1;
done:
    return ret;
}
