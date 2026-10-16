#include "ctx.h"

extern s32 *D_80136814_mdecStatusReg;

s32 DecDCT_ReadStatus_801365E8(void) {
    return *D_80136814_mdecStatusReg;
}
