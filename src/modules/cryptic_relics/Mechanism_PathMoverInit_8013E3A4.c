#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void CrypticRelics_PathLerp_8013E54C(RoomObj *);

s32 Mechanism_PathMoverInit_8013E3A4(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }

        e->state = 2;

        while (obj->unk32 < e->unkC * 2 + 1) {
            CrypticRelics_PathLerp_8013E54C(obj);
        }
    }

    return 0;
}
