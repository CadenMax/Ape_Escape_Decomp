#include "ctx.h"

extern void Snd_StopSE_800A337C(s32);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);

// Stops `voice` (as returned by Sound_PlaySE for `sound`); a negative
// voice is ignored.
s32 Sound_StopSE_80088144(s32 sound, s32 voice) {
    s16 id;

    if (voice < 0) {
        return 0;
    }
    id = voice;
    Snd_StopSE_800A337C(id);
    if ((sound & -0x1000) != 0) {
        return 0;
    }
    Sound_ReleaseLoopSlot_800882E4(sound, id);
    return 0;
}
