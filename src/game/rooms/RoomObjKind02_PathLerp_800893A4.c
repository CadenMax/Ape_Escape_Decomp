#include "ctx.h"
#include "game.h"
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
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
    s16 unk32;
} Struct8008A9FC;

typedef struct PathNode {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames: kind 2 lerps toward this node over duration * 2 frames; a node reached with duration <= 0 is passed at once (base set to it, target = its next)
    s16 next;                           // index of the next path node
} PathNode;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern void RoomObj_RotateRiders_8008AC90(Struct8008A9FC *, Vec3s16 *, s16);
extern void RoomObj_SpinModel_8008B140(Struct8008A9FC *);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008A9FC *);
extern void RoomObj_StepSpin_8008B308(Struct8008A9FC *);

s32 RoomObjKind02_PathLerp_800893A4(Struct8008A9FC *obj, s16 id) {
    Vec3s16 v;
    PathNode *node;
    s16 idx;
    s16 nx;
    s16 ny;
    s16 nz;
    s32 den;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = obj->unk22;
    if (idx < 0) {
        return 0;
    }

    node = &((PathNode *)D_800EC410_game.pathNodes)[idx];
    den = node->duration * 2;
    dx = obj->phase * (node->x - obj->baseX) / den;
    dy = obj->phase * (node->y - obj->baseY) / den;
    dz = obj->phase * (node->z - obj->baseZ) / den;

    nx = obj->baseX + dx;
    ny = obj->baseY + dy;
    nz = obj->baseZ + dz;
    v.x = nx - obj->x;
    v.y = ny - obj->y;
    v.z = nz - obj->z;
    RoomObj_MoveRiders_8008AB4C(obj, &v, id);

    v.x = nx;
    v.y = ny;
    v.z = nz;
    RoomObj_RotateRiders_8008AC90(obj, &v, id);

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = nx;
        D_800B4E24_roomModels[obj->model].posY = ny;
        D_800B4E24_roomModels[obj->model].posZ = nz;
        RoomObj_SpinModel_8008B140(obj);
    }

    obj->x = nx;
    obj->y = ny;
    obj->z = nz;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    RoomObj_StepSpin_8008B308(obj);

    obj->phase++;
    obj->unk32++;

    if (obj->phase < node->duration * 2) {
        return 0;
    }

    obj->phase = 0;
    obj->unk22 = node->next;
    if (((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
        obj->baseX = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].x;
        obj->baseY = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].y;
        obj->baseZ = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].z;
        obj->unk22 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].next;
        obj->unk32 = 0;
    } else {
        obj->baseX = node->x;
        obj->baseY = node->y;
        obj->baseZ = node->z;
    }

    return 0;
}
