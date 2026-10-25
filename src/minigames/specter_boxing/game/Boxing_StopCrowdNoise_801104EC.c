#include "ctx.h"

extern s16 D_80135DDC_crowdVoices[3];
extern void Snd_StopSE_80128F40(s16 slot);
extern void Snd_SetSEVolScale_801291F8(s16 seq, s16 volL, s16 volR);

void Boxing_StopCrowdNoise_801104EC(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (D_80135DDC_crowdVoices[i] >= 0) {
            Snd_StopSE_80128F40((D_80135DDC_crowdVoices[i] - 0x8000));
            Snd_SetSEVolScale_801291F8(D_80135DDC_crowdVoices[i], 0x1000, 0x1000);
        }
    }
}
