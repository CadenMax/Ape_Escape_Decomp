#include "ctx.h"

extern u8 *D_801179B8;
extern u8 *D_801179BC;
extern u8 *D_801179C0;
extern u8 *D_801179C4;

s32 CD_vol_8010F470(u8 *vol) {
    *D_801179B8 = 2;
    *D_801179C0 = vol[0];
    *D_801179C4 = vol[1];
    *D_801179B8 = 3;
    *D_801179BC = vol[2];
    *D_801179C0 = vol[3];
    *D_801179C4 = 0x20;
    return 0;
}
