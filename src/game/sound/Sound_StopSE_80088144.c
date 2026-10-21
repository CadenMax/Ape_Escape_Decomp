#include "ctx.h"

extern void Snd_StopSE_800A337C(s32);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);

// Stops the SE in SndSeq slot `handle` (as returned by Sound_PlaySE for
// `sound`); a negative handle is ignored. For a plain (type 0) id it also frees the matching loop-table slot
// (Sound_ReleaseLoopSlot).
s32 Sound_StopSE_80088144(s32 sound, s32 handle) {
    s16 id;

    if (handle < 0) {
        return 0;
    }

    id = handle;
    Snd_StopSE_800A337C(id);

    if ((sound & -0x1000) != 0) {
        return 0;
    }

    Sound_ReleaseLoopSlot_800882E4(sound, id);
    return 0;
}
