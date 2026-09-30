#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg80092F54 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg80092F54;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

// Of the unk8 models starting at model unkC, rebinds the first spawnEntries[unkA].count from table unkE. In room
// 0x14 entry 5 reads CaughtTrigger entry 4, with 3 models from 0x54 (table 0x61): probably the lamps of that room's
// letter (message 25, the number of monkeys written on the lamp).
s32 CountDisplay_Update_80092F54(Arg80092F54 *self) {
    s16 idx;
    s32 count;
    s32 i;
    SpawnEntry *e;

    idx = self->unkA;
    if ((idx >= 0) && (self->unkC >= 0) && (self->unkE >= 0)) {
        e = &D_800EC410_game.spawnEntries[idx];
        count = e->count;
        for (i = 0; i < self->unk8; i++) {
            if (i < count) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->unkC + i], self->unkE);
            }
        }
    }
    return 0;
}
