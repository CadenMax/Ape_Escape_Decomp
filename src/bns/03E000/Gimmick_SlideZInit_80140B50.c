#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SlideZInit_80140B50(SpawnEntry *arg0) {
    RoomObj *obj;
    s16 temp;
    u16 sum;

    obj = &D_800EC410_game.roomObjs[arg0->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseZ = obj->z;
    if (arg0->unk14 == 0) {
        arg0->state = 0;
        arg0->unk6 = 0;
    } else {
        arg0->state = 2;
        temp = obj->sizeZ * 2;
        arg0->unk6 = temp;
        sum = obj->baseZ + temp;
        obj->z = sum;
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posZ = sum;
        }
    }
    return 0;
}
