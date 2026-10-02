#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
} Actor;

extern Game D_800EC410_game;
extern u8 *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);
extern void RoomModel_BindFromTable_80015CE8(void *, s32);

s32 Gimmick_SwapModelInit_80143600(Actor *self) {
    SpawnEntry *e;

    e = &D_800EC410_game.gimmickEntries[self->watchEntry];
    if (e->state == 1 || Save_ProgressByte_8009648C(0xD) == 5) {
        self->state = 2;
        RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + (self->model << 5), self->mesh);
    } else {
        self->state = 0;
    }
    return 0;
}
