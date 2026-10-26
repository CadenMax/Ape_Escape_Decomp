#include "ctx.h"
#include "libcd.h"
#include "mini3_libcd.h"

extern CdlCB D_801176F0_cdSyncCallback;
extern s32 D_80117668_cdComNeedsSetloc[];
extern u8 D_80117700_cdStatus;
extern s32 CD_cw(u8, u8 *, u8 *, s32);

static inline s32 cd_ctrl(u8 com, u8 *param, u8 *result) {
    CdlCB old = D_801176F0_cdSyncCallback;
    s32 cnt = 4;

    for (cnt = 3; cnt != -1; cnt--) {
        D_801176F0_cdSyncCallback = 0;

        if (com != 1 && (D_80117700_cdStatus & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }

        if (param == 0 || D_80117668_cdComNeedsSetloc[com] == 0 || CD_cw(2, param, result, 0) == 0) {
            D_801176F0_cdSyncCallback = old;

            if (CD_cw(com, param, result, 0) == 0) {
                return 0;
            }
        }
    }

    D_801176F0_cdSyncCallback = old;
    return -1;
}

s32 CdControl_8010DFDC(u8 com, u8 *param, u8 *result) {
    return cd_ctrl(com, param, result) + 1;
}
