#include "ctx.h"

extern void Snd_StopSE_800A337C(s32);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);

// Stops voice `arg1` (as returned by Sound_PlaySE for sound `arg0`); a negative
// voice is ignored.
s32 Sound_StopSE_80088144(s32 arg0, s32 arg1) {
    s16 id;

    if (arg1 < 0) {
        return 0;
    }
    id = arg1;
    Snd_StopSE_800A337C(id);
    if ((arg0 & -0x1000) != 0) {
        return 0;
    }
    Sound_ReleaseLoopSlot_800882E4(arg0, id);
    return 0;
}
