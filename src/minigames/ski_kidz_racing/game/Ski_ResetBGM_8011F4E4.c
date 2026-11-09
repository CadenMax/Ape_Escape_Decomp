#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80140372_bgmSeq = 0;

void Ski_ResetBGM_8011F4E4(void) {
    D_80140372_bgmSeq = -1;
    D_80140376_bgmIndex = -1;
    D_80140420_bgmFadeStep = 0;
    D_80140430_bgmVolume = 0;
}
