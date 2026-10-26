#include "ctx.h"
#include "mini3_libcd.h"

extern u8 *D_801179B8_cdReg0;
extern u8 *D_801179BC_cdReg1;
extern u8 *D_801179C0_cdReg2;
extern u8 *D_801179C4_cdReg3;

s32 CD_vol_8010F470(u8 *vol) {
    *D_801179B8_cdReg0 = 2;
    *D_801179C0_cdReg2 = vol[0];
    *D_801179C4_cdReg3 = vol[1];
    *D_801179B8_cdReg0 = 3;
    *D_801179BC_cdReg1 = vol[2];
    *D_801179C0_cdReg2 = vol[3];
    *D_801179C4_cdReg3 = 0x20;
    return 0;
}
