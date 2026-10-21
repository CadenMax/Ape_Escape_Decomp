#include "ctx.h"
#include "roommodel.h"

extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *arg0, s32 arg1);

s32 Mechanism_SwitchSetModel_80140404(s16 model, s16 idx, s16 offModel, s16 onModel) {
    if ((offModel >= 0) && (onModel >= 0) && (model >= 0)) {
        RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[model], idx);
    }

    return 0;
}
