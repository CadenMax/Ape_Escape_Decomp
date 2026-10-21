#include "ctx.h"
#include "roommodel.h"

typedef struct Thing {
    u16 x;                              // RoomObj.x
    u16 y;                              // RoomObj.y
    u16 z;                              // RoomObj.z
    u8 pad6[0x8];
    s16 model;                          // RoomObj.model (-1 = none)
} Thing;

extern RoomModel *D_800B4E24_roomModels;

s32 SlideDoor_Move_8008FBB0(Thing *obj, s16 dir, s16 step) {
    if (obj->model < 0) {
        return 0;
    }

    if (dir >= 8 && dir <= 15) {
        obj->y += step;
        D_800B4E24_roomModels[obj->model].posY += step;
    }

    switch (dir) {
    case 0:
    case 5:
    case 8:
    case 13:
        obj->x += step;
        D_800B4E24_roomModels[obj->model].posX += step;
        break;
    case 1:
    case 4:
    case 9:
    case 12:
        obj->x -= step;
        D_800B4E24_roomModels[obj->model].posX -= step;
        break;
    case 2:
    case 7:
    case 10:
    case 15:
        obj->z -= step;
        D_800B4E24_roomModels[obj->model].posZ -= step;
        break;
    case 3:
    case 6:
    case 11:
    case 14:
        obj->z += step;
        D_800B4E24_roomModels[obj->model].posZ += step;
        break;
    }

    return 0;
}
