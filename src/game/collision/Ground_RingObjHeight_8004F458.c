#include "ctx.h"

typedef struct UnkStruct8004F458 {
    s16 x;                              // 0x00 RoomObj.x
    s16 unk2;
    s16 z;                              // 0x04 RoomObj.z
    s16 sizeX;                          // 0x06 RoomObj.sizeX: the ring radius
    s16 sizeY;                          // 0x08 RoomObj.sizeY: the returned height
} UnkStruct8004F458;

typedef struct UnkStruct8004F458B {
    s32 x;                              // point x
    s32 unk4;
    s32 z;                              // point z
} UnkStruct8004F458B;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

s32 Ground_RingObjHeight_8004F458(UnkStruct8004F458 *obj, UnkStruct8004F458B *pos, s32 *height) {
    s32 range;
    s32 half;
    s32 dist;
    s16 base;

    *height = 0;
    range = (obj->sizeX * 75) / 1000;
    if (range < 0x40) {
        range = 0x40;
    }

    dist = Vec_Length_80046638(obj->x - pos->x, 0, obj->z - pos->z);
    base = obj->sizeX;
    half = range / 2;
    if ((base - half) >= dist || dist >= (base + half)) {
        return 0;
    }

    *height = obj->sizeY;
    return 1;
}
