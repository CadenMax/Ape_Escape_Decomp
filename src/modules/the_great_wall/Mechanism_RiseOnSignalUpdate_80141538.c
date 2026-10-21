#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 raised;                         // how far above baseY it has risen (y grows down: y = baseY - raised)
    s16 watchEntry;                     // spawn entry whose state 2 raises it (y grows down)
} EntityA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_RiseOnSignalUpdate_80141538(EntityA *self) {
    RoomObj *obj;
    Mechanism *signal;
    s16 newY;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        signal = &D_800EC410_game.mechanisms[self->watchEntry];
        if (signal->state == 2) {
            self->state = 1;
            self->raised = 0;
        }
        break;
    case 1:
        self->raised += 0x20;
        if (obj->sizeY < self->raised) {
            self->raised = obj->sizeY;
            self->state = 2;
            Sound_PlaySE_800878D0(0x81);
        }

        newY = obj->baseY - self->raised;
        obj->y = newY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = newY;
        }
        break;
    case 2:
        break;
    }

    return 0;
}
