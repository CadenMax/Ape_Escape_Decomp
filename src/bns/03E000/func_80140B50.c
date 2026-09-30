#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08[6];
    s16 unk14;
} Ent;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80140B50(Ent *arg0) {
    RoomObj *obj;
    s16 temp;
    u16 sum;

    obj = &D_800EC410.roomObjs[arg0->unk04];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseZ = obj->z;
    if (arg0->unk14 == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
    } else {
        arg0->unk02 = 2;
        temp = obj->sizeZ * 2;
        arg0->unk06 = temp;
        sum = obj->baseZ + temp;
        obj->z = sum;
        if (obj->model >= 0) {
            D_800B4E24[obj->model].posZ = sum;
        }
    }
    return 0;
}
