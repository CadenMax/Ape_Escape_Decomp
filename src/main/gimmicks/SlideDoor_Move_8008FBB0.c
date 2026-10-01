#include "ctx.h"
#include "roommodel.h"

typedef struct Thing {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[0x8];
    s16 unkE;
} Thing;

extern RoomModel *D_800B4E24_roomModels;

s32 SlideDoor_Move_8008FBB0(Thing *obj, s16 dir, s16 step) {
    if (obj->unkE < 0) {
        return 0;
    }
    if (dir >= 8 && dir <= 15) {
        obj->unk2 += step;
        D_800B4E24_roomModels[obj->unkE].posY += step;
    }
    switch (dir) {
    case 0:
    case 5:
    case 8:
    case 13:
        obj->unk0 += step;
        D_800B4E24_roomModels[obj->unkE].posX += step;
        break;
    case 1:
    case 4:
    case 9:
    case 12:
        obj->unk0 -= step;
        D_800B4E24_roomModels[obj->unkE].posX -= step;
        break;
    case 2:
    case 7:
    case 10:
    case 15:
        obj->unk4 -= step;
        D_800B4E24_roomModels[obj->unkE].posZ -= step;
        break;
    case 3:
    case 6:
    case 11:
    case 14:
        obj->unk4 += step;
        D_800B4E24_roomModels[obj->unkE].posZ += step;
        break;
    }
    return 0;
}
