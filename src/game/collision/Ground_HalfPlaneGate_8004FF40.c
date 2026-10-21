#include "ctx.h"

typedef struct {
    s16 x;                              // 0x00 RoomObj.x
    u8 pad2[0x2];
    s16 z;                              // 0x04 RoomObj.z
    u8 pad6[0xA];
    u8 subShape;                        // 0x10 low byte of RoomObj.shape
} Trigger;

typedef struct {
    s32 x;                              // point x
    u8 pad4[0x4];
    s32 z;                              // point z
} Pos;

// room object sub-shapes 0x4E-0x51: true when the point is on one side (z <, x <, z >, x >) of the object's centre line
s32 Ground_HalfPlaneGate_8004FF40(Trigger *obj, Pos *pos) {
    switch (obj->subShape) {
    case 0x4E:
        if (pos->z < obj->z) {
            return 1;
        }
        break;
    case 0x4F:
        if (pos->x < obj->x) {
            return 1;
        }
        break;
    case 0x50:
        if (obj->z < pos->z) {
            return 1;
        }
        break;
    case 0x51:
        if (obj->x < pos->x) {
            return 1;
        }
        break;
    }

    return 0;
}
