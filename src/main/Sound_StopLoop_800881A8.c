#include "ctx.h"

extern void Snd_StopSE_800A337C(s32);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);

// Stops a looping sound started by Sound_StartLoop (handle < 0 is ignored).
s32 Sound_StopLoop_800881A8(s16 arg0, s32 arg1) {
    s16 val;

    if (arg1 < 0) {
        return 0;
    }
    val = arg1;
    Snd_StopSE_800A337C(val);
    Sound_ReleaseLoopSlot_800882E4(arg0, val);
    return 0;
}
