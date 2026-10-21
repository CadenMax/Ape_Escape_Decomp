#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg801436A8 {
    s16 unk0;
    u16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 timer;                          // frame counter of BossRoomUpdate's state 4 (Game_Transition(0x12) once it passes limit)
    u16 startState;                     // state the mechanism starts in (copied to state); 5 sets entry `index` from 4 to 5 and hides that entry's object
    s16 unkA;
    s16 index;                          // spawn entry BossRoomUpdate sets from state 4 to 5 (SE 0xB3) once `ready` is set; Init does the same and hides its object when starting in state 5 or in Time Attack (game mode 0x13)
} Arg801436A8;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_BossRoomInit_801436A8(Arg801436A8 *self) {
    Mechanism *ent;
    RoomObj *obj;
    s32 model;
    s32 model2;
    s32 state;
    u16 raw;

    if (D_800EC410_game.gameMode == 0x13) {
        ent = &D_800EC410_game.mechanisms[self->index];
        if (ent->state == 4) {
            ent->state = 5;
        }

        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        model = obj->model;
        obj->flags |= 0x8000;

        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        self->state = 5;
        return 0;
    }

    raw = self->startState;
    self->timer = 0;
    self->state = raw;
    state = (s16) raw;
    if (state == 5) {
        ent = &D_800EC410_game.mechanisms[self->index];
        if (ent->state == 4) {
            ent->state = state;
        }

        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        model2 = obj->model;
        obj->flags |= 0x8000;

        if (model2 >= 0) {
            D_800B4E24_roomModels[model2].areaMask = 0;
        }
    }

    return 0;
}
