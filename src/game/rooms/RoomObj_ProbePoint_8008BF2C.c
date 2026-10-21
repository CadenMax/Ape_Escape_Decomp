#include "ctx.h"

typedef struct Thing {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    u16 shape;                          // RoomObj.shape (include/roomobj.h:28)
} Thing;

s32 RoomObj_ProbePoint_8008BF2C(Thing *obj, SVECTOR *out) {
    out->vx = obj->x;
    out->vy = obj->y;
    out->vz = obj->z;

    if ((obj->shape & 0xF000) != 0x4000) {
        return 0;
    }

    switch (obj->shape & 0xF00) {
    case 0x000:
        out->vx += obj->sizeX / 2;
        out->vz += obj->sizeZ / 2;
        break;
    case 0x400:
        out->vx += obj->sizeX / 2;
        out->vz -= obj->sizeZ / 2;
        break;
    case 0x800:
        out->vx -= obj->sizeX / 2;
        out->vz -= obj->sizeZ / 2;
        break;
    case 0xC00:
        out->vx -= obj->sizeX / 2;
        out->vz += obj->sizeZ / 2;
        break;
    }

    return 0;
}
