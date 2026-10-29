// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80117700_cdStatus
#include "ctx.h"
#include "libetc.h"
#include "mini3_libcd.h"

// Declared as `s32 D_80117700_cdStatus` (mini3_libcd.h declares `u8 D_80117700_cdStatus`): the shipped code in this
// file needs it.
extern s32 D_80117700_cdStatus;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_8010FC48_callback[];

extern void InterruptCallback(s32, u8 *);

void CD_initintr_8010F6BC(void) {
    D_801176F4_cdReadyCallback = 0;
    D_801176F0_cdSyncCallback = 0;
    D_80117704_cdStatus1 = 0;
    D_80117700_cdStatus = 0;
    ResetCallback();
    InterruptCallback(2, D_8010FC48_callback);
}
