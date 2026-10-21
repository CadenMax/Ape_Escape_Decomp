#include "ctx.h"

extern s32 Snd_WaitTickIdle_80132B44(void);
extern s32 Snd_StartSE_80130114(s32 arg0, s32 arg1, s32 arg2);

s32 Snd_PlaySE_8013491C(s32 bank, s32 prog, s32 key) {
    s32 ret;

    if (Snd_WaitTickIdle_80132B44() == 0) {
        ret = (s16)Snd_StartSE_80130114(bank & 0xFF, prog & 0xFF, key & 0xFF);
    } else {
        ret = -1;
    }

    return ret;
}
