#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_ProgressCutsceneInit_8013D000(SpawnEntry *self) {
    RoomObj *obj;
    SpawnEntry *ent;

    self->state = self->unk8;
    self->unk6 = 0;
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    if (self->state == 5) {
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
        ent = &D_800EC410_game.gimmickEntries[self->unkE];
        ent->unkC = 1;
        ent = &D_800EC410_game.gimmickEntries[self->unk10];
        ent->unkC = 1;
    } else if ((u16)(self->state - 2) < 2) {
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
    }
    return 0;
}
