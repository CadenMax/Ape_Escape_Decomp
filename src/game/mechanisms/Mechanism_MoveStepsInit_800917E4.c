#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Mechanism init paired with Mechanism_MoveStepsUpdate_8009184C (bns 042800, 05D800, 0C3000): room object mode 1 (links only), model hidden (areaMask 0), state 0. Mechanism_Trigger_8008FD10's type 6/22 case shows the model, sets state 1 and mode 2; room 0x0F's entries are type 22 and a TouchSwitch trigger extends them (seen in PCSX-Redux, in-game tests round 14) (room 0x29's are type 0 in its save RAM).
s32 Mechanism_MoveStepsInit_800917E4(Mechanism *e) {
    RoomObj *obj;
    s32 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    model = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    e->state = 0;
    e->unk6 = 0;
    return 0;
}
