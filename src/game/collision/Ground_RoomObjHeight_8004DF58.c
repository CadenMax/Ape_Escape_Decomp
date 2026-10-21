#include "ctx.h"

typedef struct Box {
    s16 sizeX;                          // RoomObj.sizeX
    s16 sizeY;                          // height: returned as the box top offset (RoomObj.sizeY)
    s16 sizeZ;                          // RoomObj.sizeZ
} Box;

typedef struct Pos {
    s32 x;                              // x (absolute or relative to the object, per test)
    s32 y;                              // y (absolute or relative to the object, per test)
    s32 z;                              // z (absolute or relative to the object, per test)
} Pos;

typedef struct Obj {
    s16 x;
    s16 y;
    s16 z;
    Box box;
    u8 pad0C[4];
    u16 type;
    u8 pad12[2];
    u16 flags;
} Obj;

typedef s32 (*ColFn)(s16, Box *, Pos *, s32 *);

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern ColFn D_800AF260_groundShapes[];

extern s32 Collision_ShapeFilter_80079A88(s16, s16);
extern s32 Ground_HalfPlaneGate_8004FF40(Obj *, Pos *);
extern s32 Ground_RingObjHeight_8004F458(Obj *, Pos *, s32 *);
extern s32 Ground_CurvedRampHeight_8004F9A4(Obj *, Pos *, Pos *, SVECTOR *);
extern s32 Ground_ShapeHalfCylinder_8004FFE8(s32, Box *, Pos *, s32 *);
extern s32 Ground_LyingTubeHeight_800500F8(s32, Box *, Pos *, s32 *);
extern s32 Ground_RampObjTest_8004F534(Obj *, Pos *, s32 *);
extern s32 Vec_Length_80046638(s32, s32, s32);

s32 Ground_RoomObjHeight_8004DF58(Obj *o, s32 x, s32 y, s32 z) {
    Pos v;
    s32 out[2];
    Pos n;
    SVECTOR sv;
    s16 k;
    s32 r;

    if (Collision_ShapeFilter_80079A88(o->type, o->flags & 0x8000) == 0) {
        return 0;
    }

    switch (o->type & 0xF000) {
    case 0x3000:
    case 0x9000:
        k = o->type & 0xFF;
        if (k == 0x36 || k == 0x44 || (k >= 0x4E && k < 0x52)) {
            if (k != 0x44) {
                return 0;
            }

            v.x = x;
            v.y = y;
            v.z = z;

            if ((k >= 0x4E && k < 0x52) && Ground_HalfPlaneGate_8004FF40(o, &v) == 0) {
                return 0;
            }

            if (Ground_RingObjHeight_8004F458(o, &v, out) == 0) {
                return 0;
            }

            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            return out[0];
        }

        if ((k >= 0x46 && k < 0x4A)) {
            v.x = x;
            v.y = y;
            v.z = z;
            n.x = 0;
            n.y = 0;
            n.z = 0;
            r = Ground_CurvedRampHeight_8004F9A4(o, &v, &n, &sv);
            if (r < 0) {
                return 0;
            }

            D_800AF3CC_groundSlopeX = sv.vx;
            D_800AF3D0_groundSlopeZ = sv.vy;
            return r;
        }

        if ((k >= 0x24 && k < 0x26)) {
            v.x = x - o->x;
            v.z = z - o->z;
            v.y = y - o->y;

            if (Ground_ShapeHalfCylinder_8004FFE8(k, &o->box, &v, out) == 0) {
                return 0;
            }

            return out[0];
        }

        if ((k >= 0x53 && k < 0x55)) {
            v.x = x - o->x;
            v.z = z - o->z;
            v.y = y - o->y;

            if (Ground_LyingTubeHeight_800500F8(k, &o->box, &v, out) == 0) {
                return 0;
            }

            return out[0];
        }

        if (k == 0x52) {
            return 0;
        }

        if (Vec_Length_80046638(o->x - x, 0, o->z - z) >= o->box.sizeX || o->y < y) {
            return 0;
        }

        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = 0;
        return o->box.sizeY;
    case 0x1000:
        if ((u32)((o->type & 0xFF) - 0x4A) < 4) {
            v.x = x;
            v.y = y;
            v.z = z;

            if (Ground_RampObjTest_8004F534(o, &v, out) == 0) {
                return 0;
            }

            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            return out[0];
        }

        return 0;
    case 0x2000:
    case 0x4000:
        if (o->x + o->box.sizeX < x || x < o->x - o->box.sizeX ||
            o->z + o->box.sizeZ < z || z < o->z - o->box.sizeZ || o->y < y) {
            return 0;
        }

        v.x = x - o->x;
        v.z = z - o->z;
        v.y = y;
        k = o->type & 0xFF;
        out[0] = o->y;
        if (D_800AF260_groundShapes[k](k, &o->box, &v, out) == 0) {
            return 0;
        }

        return out[0];
    default:
        if (o->x + o->box.sizeX < x || x < o->x - o->box.sizeX ||
            o->z + o->box.sizeZ < z || z < o->z - o->box.sizeZ) {
            return 0;
        }

        if (o->y < y) {
            return 0;
        }

        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = 0;
        return o->box.sizeY;
    }
}
