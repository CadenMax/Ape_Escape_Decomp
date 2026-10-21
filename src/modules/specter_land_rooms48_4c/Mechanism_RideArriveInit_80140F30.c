#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void SpecterLand_RideStop_801402D8(RoomObj *e, s32 idx);
extern void SpecterLand_RideStopSounds_801402F8(void);

s32 Mechanism_RideArriveInit_80140F30(Mechanism *self) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410_game.roomObjs[self->roomObj];

    if (D_800EC410_game.entrance == 0) {
        self->state = 0;
        e->flags = (e->flags & 0xFFF0) | 2;
    } else {
        self->state = 5;
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        SpecterLand_RideStop_801402D8(e, idx);
        SpecterLand_RideStopSounds_801402F8();
    }

    self->unk6 = 0;
    return 0;
}
