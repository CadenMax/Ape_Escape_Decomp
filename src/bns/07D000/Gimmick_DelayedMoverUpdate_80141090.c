#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
} Arg0;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Gimmick_DelayedMoverUpdate_80141090(Arg0 *e) {
    RoomObj *obj;
    s16 model;
    u16 count;

    obj = D_800EC410_game.roomObjs + e->unk4;
    if (e->unk2 == 0) {
        count = e->unk6 + 1;
        e->unk6 = count;
        if (e->unk8 < (s16)count) {
            e->unk2 = 1;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFFU;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
    }
    return 0;
}
