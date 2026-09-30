#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_80170F48;
extern u8 *D_80170F4C_sndChannel;

s16 Snd_StartFade_80126A54(s16 arg0, s16 arg1, u16 arg2, s16 arg3) {
    SndSeq *p;
    u8 ret;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    if (arg2 == 0xFFFF) {
        D_80170F48 = p->data;
        p->fade.f.mOn[0] = 1;
        p->fade.f.mTarget[0] = arg3;
        p->fade.f.mLeft[0] = arg1;
        p->fade.f.mLen[0] = arg1;
        p->fade.f.mFrom[0] = D_80170F48[0];
        ret = D_80170F48[0];
    } else {
        D_80170F4C_sndChannel = p->data + (arg2 * 0x10 + 0x10);
        p->fade.f.on[arg2] = 1;
        p->fade.f.target[arg2] = arg3;
        p->fade.f.left[arg2] = arg1;
        p->fade.f.len[arg2] = arg1;
        p->fade.f.from[arg2] = D_80170F4C_sndChannel[3];
        ret = D_80170F4C_sndChannel[3];
    }
    p->fading = 1;
    return ret;
}
