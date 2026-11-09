#include "ctx.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135DE8_orbitPitch = 0;
s16 D_80135DEA_orbitYawBase = 0;

void Boxing_StartCameraOrbit_80110364(s16 pitch) {
    D_80135DE8_orbitPitch = pitch;
    D_80135DEA_orbitYawBase = Boxing_Rand_80111D38();
}
