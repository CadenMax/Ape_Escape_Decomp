#include "ctx.h"

extern void Snd_StopSE_800A337C(s32);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);

// Stops a looping sound and frees its loop-table slot (Sound_ReleaseLoopSlot); handle < 0 is ignored. Callers:
// the monkeys' Sound_StartLoop sounds 0x602D / 0x6050 and the Specter Land ride's 0x50AD / 0x50AE
// (Sound_PlayLoopedAddSlot).
s32 Sound_StopLoop_800881A8(s16 sound, s32 handle) {
    s16 val;

    if (handle < 0) {
        return 0;
    }

    val = handle;
    Snd_StopSE_800A337C(val);
    Sound_ReleaseLoopSlot_800882E4(sound, val);
    return 0;
}
