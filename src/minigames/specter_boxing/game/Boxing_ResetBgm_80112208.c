#include "ctx.h"

extern s16 D_80135DC0_bgmSeq;
extern s16 D_80135DC2_bgmIndex;
extern s16 D_80135DCA_bgmFadeStep;
extern s16 D_80135DCC_bgmVolume;

void Boxing_ResetBgm_80112208(void) {
    D_80135DC0_bgmSeq = -1;
    D_80135DC2_bgmIndex = -1;
    D_80135DCA_bgmFadeStep = 0;
    D_80135DCC_bgmVolume = 0;
}
