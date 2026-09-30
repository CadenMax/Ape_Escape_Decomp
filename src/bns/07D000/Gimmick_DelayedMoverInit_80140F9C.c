#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Gimmick_DelayedMoverUpdate_80141090(SpawnEntry *);
extern void Gimmick_MoverPathStep_80141134(RoomObj *);

s32 Gimmick_DelayedMoverInit_80140F9C(SpawnEntry *arg0) {
    RoomObj *ent;
    s32 i;
    s16 temp;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    ent->flags = (ent->flags & 0xFFF0) | 1;
    temp = arg0->unkC;
    arg0->state = 0;
    arg0->unk6 = 0;
    ent->model = temp;
    if (temp >= 0) {
        D_800B4E24_roomModels[temp].areaMask = 0;
    }
    for (i = 0; i < arg0->unkA; i++) {
        Gimmick_DelayedMoverUpdate_80141090(arg0);
        if ((ent->flags & 0xF) != 1) {
            Gimmick_MoverPathStep_80141134(ent);
        }
    }
    return 0;
}
