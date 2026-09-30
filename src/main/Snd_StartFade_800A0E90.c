#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800B4EA0_sndChannel;
extern u8 *D_800B4EA4;

s16 Snd_StartFade_800A0E90(s16 arg0, s16 arg1, u16 arg2, s16 arg3) {
    SndSeq *p;
    u8 ret;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    if (arg2 == 0xFFFF) {
        D_800B4EA4 = p->data;
        p->fade.f.mOn[0] = 1;
        p->fade.f.mTarget[0] = arg3;
        p->fade.f.mLeft[0] = arg1;
        p->fade.f.mLen[0] = arg1;
        p->fade.f.mFrom[0] = D_800B4EA4[0];
        ret = D_800B4EA4[0];
    } else {
        D_800B4EA0_sndChannel = p->data + (arg2 * 0x10 + 0x10);
        p->fade.f.on[arg2] = 1;
        p->fade.f.target[arg2] = arg3;
        p->fade.f.left[arg2] = arg1;
        p->fade.f.len[arg2] = arg1;
        p->fade.f.from[arg2] = D_800B4EA0_sndChannel[3];
        ret = D_800B4EA0_sndChannel[3];
    }
    p->fading = 1;
    return ret;
}
