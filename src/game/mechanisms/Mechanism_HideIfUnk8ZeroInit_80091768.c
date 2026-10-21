#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Mechanism init paired with the empty update Mechanism_EmptyUpdate_800917DC (6 tables): room object mode 1 (links only), state 0; unk8 == 0 hides the model (areaMask 0).
s32 Mechanism_HideIfUnk8ZeroInit_80091768(Mechanism *e) {
    RoomObj *obj;
    s32 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->unk6 = 0;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    return 0;
}
