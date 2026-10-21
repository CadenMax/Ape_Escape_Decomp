#include "ctx.h"
#include "roommodel.h"

typedef struct Arg0 {
    u16 x;                              // RoomObj.x (include/roomobj.h:14)
    u16 y;                              // RoomObj.y (include/roomobj.h:15)
    u16 z;                              // RoomObj.z (include/roomobj.h:16)
    s8 pad6[0x6];
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s8 pad10[0x8];
    u16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s8 pad1A[0xA];
    u16 baseX;                          // RoomObj.baseX (include/roomobj.h:49)
    u16 baseY;                          // RoomObj.baseY (include/roomobj.h:50)
    u16 baseZ;                          // RoomObj.baseZ (include/roomobj.h:51)
    s8 pad2A[0x8];
    s16 unk32;
} Arg0;

extern RoomModel *D_800B4E24_roomModels;

s32 RoomObj_ResetToBase_8008BE94(Arg0 *obj) {
    s32 idx;

    obj->flags = (obj->flags & 0x8000) | 1;
    obj->x = obj->baseX;
    obj->y = obj->baseY;
    obj->z = obj->baseZ;
    idx = obj->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posX = obj->x;
        D_800B4E24_roomModels[obj->model].posY = obj->y;
        D_800B4E24_roomModels[obj->model].posZ = obj->z;
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }

    obj->unk32 = 0;
    obj->phase = 0;
    return 0;
}
