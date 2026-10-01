#include "ctx.h"

extern u8 *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

s32 Gimmick_SwapModel_80090F34(s16 model, s16 arg1, s16 arg2, s16 arg3) {
    if (arg2 >= 0 && arg3 >= 0 && model >= 0) {
        RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + model * 32, arg1);
    }
    return 0;
}
