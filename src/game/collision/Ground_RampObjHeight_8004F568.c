#include "ctx.h"

typedef struct {
    s16 x;                              // 0x00 RoomObj.x
    s16 unk2;
    s16 z;                              // 0x04 RoomObj.z
    s16 sizeX;                          // 0x06 RoomObj.sizeX: the ramp half-length (along x for 0x4A/0x4C, along z otherwise)
    s16 sizeY;                          // 0x08 RoomObj.sizeY: height at the high end
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ: half the height at the low end (sizeZ * 2)
    s16 unkC;
    s16 unkE;
    u8 subShape;                        // 0x10 low byte of RoomObj.shape
    u8 pad11[0x1B];
    s16 unk2C;                          // compared with 0 (sub-shapes 0x4A/0x4C) or 0x5A (0x4B/0x4D) to pick which end of the ramp is high (a facing in degrees: unverified); RoomObj +0x2C is the per-kind unk2C
} Ent;

typedef struct {
    s32 x;                              // point x
    s32 unk4;
    s32 z;                              // point z
} Pnt;

extern int abs(int);

s32 Ground_RampObjHeight_8004F568(Ent *obj, Pnt *pos) {
    s32 limit = 0x48;
    s32 x = obj->x;
    s32 px = pos->x;
    s32 z = obj->z;
    s32 pz = pos->z;
    s32 dx = px - x;
    s32 dz = pz - z;
    s32 h;
    s32 h2;
    s32 d;

    if ((obj->subShape == 0x4A) || (obj->subShape == 0x4C)) {
        h = obj->sizeX;
        if ((abs(dx) > h) || (abs(dz) > limit)) {
            return 0;
        }

        if (obj->unk2C == 0) {
            d = (x + h) - px;
        } else {
            d = px - (x - h);
        }

        return (obj->sizeZ * 2) + (((obj->sizeY - (obj->sizeZ * 2)) * d) / (obj->sizeX * 2));
    } else {
        h2 = obj->sizeX;
        if ((abs(dz) > h2) || (abs(dx) > limit)) {
            return 0;
        }

        if (obj->unk2C == 0x5A) {
            d = (z + h2) - pz;
        } else {
            d = pz - (z - h2);
        }

        return (obj->sizeZ * 2) + (((obj->sizeY - (obj->sizeZ * 2)) * d) / (obj->sizeX * 2));
    }
}
