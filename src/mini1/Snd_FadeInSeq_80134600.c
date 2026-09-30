#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_80180708;

extern void Snd_SetSeqVolume_80133C00(s32, s32);
extern void Snd_PlaySeq_801342A0(s32);
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s32 Snd_FadeInSeq_80134600(s16 arg0, s16 arg1, s16 arg2) {
    s32 idx;
    SndSeq *p;
    u8 *ptr;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
    idx = arg0;
    p = &p[idx];
    ptr = p->data;
    D_80180708 = ptr;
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
                Snd_SetSeqVolume_80133C00(idx, 0);
                Snd_PlaySeq_801342A0(idx);
                p->fadeStop = 0;
            }
            ret = Snd_StartFade_80132574(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
