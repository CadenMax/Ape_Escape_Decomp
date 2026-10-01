#include "ctx.h"

typedef struct Struct8008900C {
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
    s16 unk34;
    s16 unk36;
} Struct8008900C;

extern s16 RoomObj_QuadrantBit_80088A94(s16, s16);

s16 RoomObj_AreaMask_80088ACC(Struct8008900C *obj) {
    s16 x;
    s16 z;
    s16 dx;
    s16 dz;
    s16 xp;
    s16 zp;
    s16 ret;

    x = obj->x;
    dx = obj->sizeX;
    z = obj->z;
    dz = obj->sizeZ;
    xp = x + dx;
    zp = z + dz;
    ret = RoomObj_QuadrantBit_80088A94(xp, zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), (s16)(z - dz));
    ret |= RoomObj_QuadrantBit_80088A94(xp, (s16)(z - dz));
    return ret;
}
