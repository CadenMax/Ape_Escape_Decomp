#include "ctx.h"
#include "ski.h"

extern SkiLoopVoices D_8016F258_loopSEVoices[];
extern void Snd_StopSE_80134A60(s16);

void Ski_StopLoopVoices_801172AC(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].voice0);
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].voice1);
    }
}
