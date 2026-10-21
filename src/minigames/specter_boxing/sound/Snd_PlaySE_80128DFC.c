#include "ctx.h"

extern s32 Snd_WaitTickIdle_80127024(void);
extern s32 Snd_StartSE_801245F4(s32, s32, s32);

s32 Snd_PlaySE_80128DFC(s32 bank, s32 prog, s32 key) {
    s32 ret;

    if (Snd_WaitTickIdle_80127024() == 0) {
        ret = (s16)Snd_StartSE_801245F4(bank & 0xFF, prog & 0xFF, key & 0xFF);
    } else {
        ret = -1;
    }

    return ret;
}
