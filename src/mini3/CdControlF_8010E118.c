#include "ctx.h"

extern void (*D_801176F0_cdSyncCallback)(u8, u8 *);
extern s32 D_80117668_cdComNeedsSetloc[];
extern u8 D_80117700_cdStatus;
extern s32 func_8010F064(u8, u8 *, u8 *, s32);

static inline s32 cd_ctrlf(u8 com, u8 *param) {
    void (*old)(u8, u8 *) = D_801176F0_cdSyncCallback;
    s32 cnt = 4;

    for (cnt = 3; cnt != -1; cnt--) {
        D_801176F0_cdSyncCallback = 0;
        if (com != 1 && (D_80117700_cdStatus & 0x10)) {
            func_8010F064(1, 0, 0, 0);
        }
        if (param == 0 || D_80117668_cdComNeedsSetloc[com] == 0 || func_8010F064(2, param, 0, 0) == 0) {
            D_801176F0_cdSyncCallback = old;
            if (func_8010F064(com, param, 0, 1) == 0) {
                return 0;
            }
        }
    }
    D_801176F0_cdSyncCallback = old;
    return -1;
}

s32 CdControlF_8010E118(u8 com, u8 *param) {
    return cd_ctrlf(com, param) + 1;
}
