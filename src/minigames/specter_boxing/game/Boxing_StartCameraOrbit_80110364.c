#include "ctx.h"
#include "boxing.h"

void Boxing_StartCameraOrbit_80110364(s16 pitch) {
    D_80135DE8_orbitPitch = pitch;
    D_80135DEA_orbitYawBase = Boxing_Rand_80111D38();
}
