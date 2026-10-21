#include "ctx.h"

typedef struct {
    s16 x;                              // 0x00 RoomObj.x
    u8 pad2[0x2];
    s16 z;                              // 0x04 RoomObj.z
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    u8 pad8[0x2];
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    u8 padC[0x4];
    u8 subShape;                        // 0x10 low byte of RoomObj.shape
} Trigger;

typedef struct {
    s32 x;                              // corner x
    s32 z;                              // corner z
} Pos;

s32 Ground_CurvedRampCentre_8004FE68(Trigger *obj, Pos *out) {
    switch (obj->subShape) {
    case 0x46:
        out->x = obj->x + obj->sizeX;
        out->z = obj->z + obj->sizeZ;
        break;
    case 0x47:
        out->x = obj->x + obj->sizeX;
        out->z = obj->z - obj->sizeZ;
        break;
    case 0x48:
        out->x = obj->x - obj->sizeX;
        out->z = obj->z - obj->sizeZ;
        break;
    case 0x49:
        out->x = obj->x - obj->sizeX;
        out->z = obj->z + obj->sizeZ;
        break;
    }

    return 0;
}
