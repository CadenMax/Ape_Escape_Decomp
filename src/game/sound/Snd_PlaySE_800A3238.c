#include "ctx.h"

extern s32 Snd_WaitTickIdle_800A1478(void);
extern s32 Snd_StartSE_8009EA20(s32 arg0, s32 arg1, s32 arg2);

s32 Snd_PlaySE_800A3238(s32 bank, s32 prog, s32 key) {
    s32 ret;

    if (Snd_WaitTickIdle_800A1478() == 0) {
        ret = (s16)Snd_StartSE_8009EA20(bank & 0xFF, prog & 0xFF, key & 0xFF);
    } else {
        ret = -1;
    }

    return ret;
}
