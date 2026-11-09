#include "ctx.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135DC0_bgmSeq = 0;
s16 D_80135DC2_bgmIndex = 0;
s16 D_80135DCA_bgmFadeStep = 0;
s16 D_80135DCC_bgmVolume = 0;

void Boxing_ResetBgm_80112208(void) {
    D_80135DC0_bgmSeq = -1;
    D_80135DC2_bgmIndex = -1;
    D_80135DCA_bgmFadeStep = 0;
    D_80135DCC_bgmVolume = 0;
}
