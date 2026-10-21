#include "ctx.h"
#include "player.h"
#include "roommodel.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008A9FC {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    s16 kind;                           // RoomObj.kind (include/roomobj.h:29)
    s16 colFlags;                       // RoomObj.colFlags (include/roomobj.h:30)
    s16 surface;                        // RoomObj.surface (include/roomobj.h:31)
    s16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s16 radius;                         // RoomObj.radius (include/roomobj.h:33)
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
    s16 areaMask;                       // RoomObj.areaMask (include/roomobj.h:43)
    s16 unk22;
    s16 baseX;                          // RoomObj.baseX (include/roomobj.h:49)
    s16 baseY;                          // RoomObj.baseY (include/roomobj.h:50)
    s16 baseZ;                          // RoomObj.baseZ (include/roomobj.h:51)
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Struct8008A9FC;

extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008A9FC *);

// D_800B3404_roomObjHandlers[10] room-object handler: carries riders by the move since last frame (x/y/z - baseX/Y/Z), copies the unk2A-2E facing to Spike while he stands on it, then syncs the model and base.
s32 RoomObjKind0A_External_8008A9FC(Struct8008A9FC *obj, s16 id) {
    Vec3s16 move;

    move.x = obj->x - obj->baseX;
    move.y = obj->y - obj->baseY;
    move.z = obj->z - obj->baseZ;
    RoomObj_MoveRiders_8008AB4C(obj, &move, id);

    if (D_800EC2F8_playerFloorObj == id) {
        if ((obj->unk2A != 0) || (obj->unk2C != 0) || (obj->unk2E != 0)) {
            D_800EC2A0_player.dir.vx = obj->unk2A;
            D_800EC2A0_player.dir.vy = obj->unk2C;
            D_800EC2A0_player.dir.vz = obj->unk2E;
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = obj->x;
        D_800B4E24_roomModels[obj->model].posY = obj->y;
        D_800B4E24_roomModels[obj->model].posZ = obj->z;
    }

    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}
