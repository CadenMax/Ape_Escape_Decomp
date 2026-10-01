#include "ctx.h"
#include "roomobj.h"
#include "roommodel.h"

extern RoomModel *D_800B4E24_roomModels;

extern s32 TimeStation_CoinCount_8013E2DC(void);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

// Shows room model unkC (table entry unkE) once TimeStation_CoinCount_8013E2DC's count reaches unk8.
s32 TimeStation_CoinModelInit_8013E280(SpawnEntry *spawn) {
    s32 need = spawn->unk8;

    if (TimeStation_CoinCount_8013E2DC() >= need) {
        RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[spawn->unkC], spawn->unkE);
    }
    return 0;
}
