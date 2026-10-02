#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013DD64_Obj {
    char pad0[8];
    s16 modelCount;                     // models in the display
    s16 watchEntry;                     // spawn entry whose count is shown
    s16 firstModel;                     // first room model of the display
    s16 mesh;                           // mesh bound to the counted models
    s16 countOffset;                    // subtracted from the watched count before it is compared with the model index
} Unk8013DD64_Obj;

extern Game D_800EC410_game;
extern u8 *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *, s16);

s32 Gimmick_CountModels_8013DD64(Unk8013DD64_Obj *obj) {
    s16 idx;
    s32 lim;
    s32 i;
    SpawnEntry *p;

    idx = obj->watchEntry;
    if ((idx >= 0) && (obj->firstModel >= 0) && (obj->mesh >= 0)) {
        p = &D_800EC410_game.gimmickEntries[idx];
        lim = p->count;
        for (i = 0; i < obj->modelCount; i++) {
            if (i < lim - obj->countOffset) {
                RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + ((obj->firstModel + i) << 5), obj->mesh);
            }
        }
    }
    return 0;
}
