#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Mechanism_Trigger_8008FD10(s32, Mechanism *);

s32 Mechanism_SinkBlockInit_8013DE90(Mechanism *e) {
    RoomObj *obj;
    s32 model;
    s32 model2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (e->unk8 == 0) {
        e->state = 0;
        e->unk6 = 0;
        obj->colFlags = 1;
        obj->kind = (obj->kind & 0xF0FF) | 0x500;
    } else {
        e->state = 2;
        Mechanism_Trigger_8008FD10(e->unkC, e);
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        obj->kind = obj->kind & 0xF0FF;
        model2 = obj->model;
        obj->y = obj->y + e->unk10;

        if (model2 >= 0) {
            D_800B4E24_roomModels[model2].posY = D_800B4E24_roomModels[model2].posY + e->unk10;
        }

        e->unk6 = 0;
    }

    return 0;
}
