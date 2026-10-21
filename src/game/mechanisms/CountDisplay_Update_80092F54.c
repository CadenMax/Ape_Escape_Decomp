#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg80092F54 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 modelCount;                     // models in the display
    s16 watchEntry;                     // mechanism whose count is shown
    s16 firstModel;                     // first room model of the display
    s16 mesh;                           // mesh bound to the counted models (RoomModel_BindFromTable)
} Arg80092F54;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

// Of the modelCount models from firstModel, rebinds the first mechanisms[watchEntry].unk16 to mesh `mesh`. In room
// 0x14 it watches CaughtTrigger entry 4 with 3 models and mesh 0x61 (seen in the running game, 2026-10-08-dossier-experiments-judged
// v-m5-room14-caught). The 3 models are icon panels stacked in a box beside the door; mesh 0x61 shows a time-net
// picture on blue on each (unbound: a monkey head on red) (seen in PCSX-Redux, in-game tests round 14).
s32 CountDisplay_Update_80092F54(Arg80092F54 *self) {
    s16 idx;
    s32 count;
    s32 i;
    Mechanism *e;

    idx = self->watchEntry;
    if ((idx >= 0) && (self->firstModel >= 0) && (self->mesh >= 0)) {
        e = &D_800EC410_game.mechanisms[idx];
        count = e->unk16;

        for (i = 0; i < self->modelCount; i++) {
            if (i < count) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->firstModel + i], self->mesh);
            }
        }
    }

    return 0;
}
