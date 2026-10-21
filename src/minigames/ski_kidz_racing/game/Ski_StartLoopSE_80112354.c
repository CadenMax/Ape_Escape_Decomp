#include "ctx.h"

typedef struct {
    u8 pad[0xC];
    s16 mixDist;            // SkiLoopSound.mixDist (include/skiracer.h)
    u8 pad2[0xE];
} Unk1C;

typedef struct {
    s16 voice0;                         // handle of loop SE 0x14
    s16 voice1;                         // handle of loop SE 0x15
} Pair;

extern s16 D_801403AC_loopSoundCount;
extern Unk1C D_80141D80_loopSounds[];
extern Pair D_8016F258_loopSEVoices[];
extern s16 Ski_PlaySEPan_8011F358(s16, s16, s16, s16);

void Ski_StartLoopSE_80112354(void) {
    s16 i;

    for (i = 0; i < D_801403AC_loopSoundCount; i++) {
        D_80141D80_loopSounds[i].mixDist = 0;
    }

    for (i = 0; i < 4; i++) {
        do {
            D_8016F258_loopSEVoices[i].voice0 = Ski_PlaySEPan_8011F358(0x14, 0, 0, 0x1000);
        } while (D_8016F258_loopSEVoices[i].voice0 < 0);

        do {
            D_8016F258_loopSEVoices[i].voice1 = Ski_PlaySEPan_8011F358(0x15, 0, 0, 0x1000);
        } while (D_8016F258_loopSEVoices[i].voice1 < 0);
    }
}
