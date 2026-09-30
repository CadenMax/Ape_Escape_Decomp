#include "ctx.h"

extern s16 D_800BCEE4;
extern s16 D_800BCEE6;
extern s32 Boxing_Rand_80111D38(void);

void Boxing_StartCameraOrbit_80110364(s16 arg0) {
    D_800BCEE4 = arg0;
    D_800BCEE6 = Boxing_Rand_80111D38();
}
