#include "ctx.h"

typedef struct {
    s16 voice0;                         // handle of loop SE 0x14
    s16 voice1;                         // handle of loop SE 0x15
} UnkStruct8016F258;

extern UnkStruct8016F258 D_8016F258_loopSEVoices[];
extern void Snd_StopSE_80134A60(s16);

void Ski_StopLoopVoices_801172AC(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].voice0);
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].voice1);
    }
}
