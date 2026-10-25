#include "ctx.h"

extern s16 D_80135DE8_orbitPitch;
extern s16 D_80135DEA_orbitYawBase;
extern s16 Boxing_Rand_80111D38(void);

void Boxing_StartCameraOrbit_80110364(s16 pitch) {
    D_80135DE8_orbitPitch = pitch;
    D_80135DEA_orbitYawBase = Boxing_Rand_80111D38();
}
