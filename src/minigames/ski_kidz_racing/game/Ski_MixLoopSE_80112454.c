#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

extern s16 D_801403AC_loopSoundCount;
extern SkiLoopSound D_80141D80_loopSounds[];
extern SkiLoopVoices D_8016F258_loopSEVoices[];
extern void Snd_SetSEVolScale_80134D18(s16 seq, s16 volL, s16 volR);
extern void Snd_SetSEPitchScale_80134DA4(s16 seq, s32 scale);

void Ski_MixLoopSE_80112454(void) {
    s16 sel[4];
    s16 mask;
    s16 k;
    s16 j;
    s16 best;
    s16 bi;
    SkiLoopSound *e;

    mask = 0;

    for (k = 3; k >= 0; k--) {
        best = -1;
        bi = -1;

        for (j = D_801403AC_loopSoundCount - 1; j >= 0; j--) {
            if ((mask >> j) & 1) {
                continue;
            }

            if (D_80141D80_loopSounds[j].mixDist != 0 && (u16)D_80141D80_loopSounds[j].mixDist < (u16)best) {
                best = D_80141D80_loopSounds[j].mixDist;
                bi = j;
            }
        }

        sel[k] = bi;

        if (bi < 0) {
            break;
        }

        mask |= 1 << bi;
    }

    for (; k >= 0; k--) {
        sel[k] = -1;
    }

    for (k = 3; k >= 0; k--) {
        if (sel[k] < 0) {
            break;
        }

        e = &D_80141D80_loopSounds[sel[k]];
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].voice0, e->voice0VolL, e->voice0VolR);
        Snd_SetSEPitchScale_80134DA4(D_8016F258_loopSEVoices[k].voice0, e->voice0Pitch);
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].voice1, e->voice1VolL, e->voice1VolR);
        Snd_SetSEPitchScale_80134DA4(D_8016F258_loopSEVoices[k].voice1, e->voice1Pitch);
    }

    for (; k >= 0; k--) {
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].voice0, 0, 0);
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].voice1, 0, 0);
    }
}
