#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Mechanism_HideIfProgressInit_8014277C(Mechanism *e) {
    RoomObj *obj;

    if (Save_ProgressByte_8009648C(5) == 5) {
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        obj->flags |= 0x8000;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }
    }

    return 0;
}
