// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801179B8_cdReg0
#define DECLARES_D_801179BC_cdReg1
#define DECLARES_D_801179C0_cdReg2
#define DECLARES_D_801179C4_cdReg3
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as `u8 *D_801179B8_cdReg0` (mini3_libcd.h declares `volatile u8 *D_801179B8_cdReg0`): the shipped code in
// this file needs it.
extern u8 *D_801179B8_cdReg0;

// Declared as `u8 *D_801179BC_cdReg1` (mini3_libcd.h declares `volatile u8 *D_801179BC_cdReg1`): the shipped code in
// this file needs it.
extern u8 *D_801179BC_cdReg1;

// Declared as `u8 *D_801179C0_cdReg2` (mini3_libcd.h declares `volatile u8 *D_801179C0_cdReg2`): the shipped code in
// this file needs it.
extern u8 *D_801179C0_cdReg2;

// Declared as `u8 *D_801179C4_cdReg3` (mini3_libcd.h declares `volatile u8 *D_801179C4_cdReg3`): the shipped code in
// this file needs it.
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
