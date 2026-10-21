#include "ctx.h"

extern u8 *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

// arg2 and arg3 are only guards: the model is bound when both (and model) are >= 0.
s32 Mechanism_SwapModel_80090F34(s16 model, s16 mesh, s16 arg2, s16 arg3) {
    if (arg2 >= 0 && arg3 >= 0 && model >= 0) {
        RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + model * 32, mesh);
    }

    return 0;
}
