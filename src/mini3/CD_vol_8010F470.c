#include "ctx.h"

extern u8 *D_801179B8;
extern u8 *D_801179BC;
extern u8 *D_801179C0;
extern u8 *D_801179C4;

s32 CD_vol_8010F470(u8 *arg0) {
    *D_801179B8 = 2;
    *D_801179C0 = arg0[0];
    *D_801179C4 = arg0[1];
    *D_801179B8 = 3;
    *D_801179BC = arg0[2];
    *D_801179C0 = arg0[3];
    *D_801179C4 = 0x20;
    return 0;
}
