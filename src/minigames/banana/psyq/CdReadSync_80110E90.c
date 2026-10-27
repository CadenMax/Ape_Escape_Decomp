// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80117A2C_cdReadState
#include "ctx.h"
#include "mini3_libcd.h"
#include "libetc.h"

// Declared as `CdReadState D_80117A2C_cdReadState` (mini3_libcd.h declares `volatile CdReadState
// D_80117A2C_cdReadState`): the shipped code in this file needs it.
extern CdReadState D_80117A2C_cdReadState;

s32 CdReadSync_80110E90(s32 mode, s32 result) {
    s32 r;

    do {
        if (VSync(-1) > D_80117A2C_cdReadState.startTime + 0x4B0) {
            r = -1;
        } else if (D_80117A2C_cdReadState.remain < 0 || VSync(-1) > D_80117A2C_cdReadState.lastTime + 0x3C) {
            LibCd_cd_read_retry_80110B0C(1);
            r = D_80117A2C_cdReadState.sectors;
        } else {
            r = D_80117A2C_cdReadState.remain;
        }
    } while (mode == 0 && r > 0);

    CdReady_8010DF94(1, (u8 *)result);
    return r;
}
