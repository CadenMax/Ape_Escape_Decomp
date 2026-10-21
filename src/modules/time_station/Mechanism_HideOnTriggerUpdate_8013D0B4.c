#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Once entry unk8 reaches state 1, switches the object's collision off (flag 0x8000) and hides its model.
s32 Mechanism_HideOnTriggerUpdate_8013D0B4(Mechanism *spawn) {
    RoomObj *obj;
    Mechanism *e;
    s32 idx = spawn->unk8;

    if (idx < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    e = &D_800EC410_game.mechanisms[idx];

    if (spawn->state == 0) {
        s32 state = e->state;
        if (state == 1) {
            spawn->state = state;
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }
    }

    return 0;
}
