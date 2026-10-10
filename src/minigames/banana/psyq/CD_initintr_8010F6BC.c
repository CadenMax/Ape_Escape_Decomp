#include "ctx.h"

extern s32 D_801176F4_cdReadyCallback;
extern s32 D_801176F0_cdSyncCallback;
extern s32 D_80117704_cdStatus1; // result byte 1 of the last CD interrupt that also set D_80117700_cdStatus (libcd CD_status1)
extern s32 D_80117700_cdStatus;
extern u8 D_8010FC48_callback[];
extern void ResetCallback(void);
extern void InterruptCallback(s32, u8 *);

void CD_initintr_8010F6BC(void) {
    D_801176F4_cdReadyCallback = 0;
    D_801176F0_cdSyncCallback = 0;
    D_80117704_cdStatus1 = 0;
    D_80117700_cdStatus = 0;
    ResetCallback();
    InterruptCallback(2, D_8010FC48_callback);
}
