#include "ctx.h"
#include "roomobj.h"
#include "roommodel.h"

extern RoomModel *D_800B4E24_roomModels;

extern s32 Monkey_RoomCaughtCheck_80097534(s32 *);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

// One room model per monkey caught in this room: binds models unkC.. (table entry unkE) for the first
// `count` of unk8 slots.
s32 Mechanism_CaughtCountModels_8013D000(Mechanism *spawn) {
    s32 count;
    s32 i;

    if (spawn->unkC >= 0 && spawn->unkE >= 0) {
        Monkey_RoomCaughtCheck_80097534(&count);

        for (i = 0; i < spawn->unk8; i++) {
            if (i < count) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[spawn->unkC + i], spawn->unkE);
            }
        }
    }

    return 0;
}
