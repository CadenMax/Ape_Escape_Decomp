#include "ctx.h"

extern s32 Snd_WaitTickIdle_800A1478(void);
extern s32 Snd_StartSE_8009EA20(s32 arg0, s32 arg1, s32 arg2);

s32 Snd_PlaySE_800A3238(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (Snd_WaitTickIdle_800A1478() == 0) {
        ret = (s16)Snd_StartSE_8009EA20(arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF);
    } else {
        ret = -1;
    }
    return ret;
}
