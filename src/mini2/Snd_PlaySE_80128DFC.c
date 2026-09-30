#include "ctx.h"

extern s32 Snd_WaitTickIdle_80127024(void);
extern s32 Snd_StartSE_801245F4(s32, s32, s32);

s32 Snd_PlaySE_80128DFC(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (Snd_WaitTickIdle_80127024() == 0) {
        ret = (s16)Snd_StartSE_801245F4(arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF);
    } else {
        ret = -1;
    }
    return ret;
}
