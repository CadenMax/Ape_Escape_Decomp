#include "ctx.h"

extern s16 D_800BCEE4_orbitPitch;
extern s16 D_800BCEE6_orbitYawBase;
extern s32 Boxing_Rand_80111D38(void);

void Boxing_StartCameraOrbit_80110364(s16 pitch) {
    D_800BCEE4_orbitPitch = pitch;
    D_800BCEE6_orbitYawBase = Boxing_Rand_80111D38();
}
