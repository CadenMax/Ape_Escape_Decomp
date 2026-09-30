#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkStruct8016F258;

extern UnkStruct8016F258 D_8016F258_loopSEVoices[];
extern void Snd_StopSE_80134A60(s16);

void Ski_StopLoopVoices_801172AC(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].unk0);
        Snd_StopSE_80134A60(D_8016F258_loopSEVoices[i].unk2);
    }
}
