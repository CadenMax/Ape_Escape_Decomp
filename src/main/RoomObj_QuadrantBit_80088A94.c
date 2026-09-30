#include "ctx.h"

// // Quadrant bit for a point relative to the origin: 1 (x<0,z<0), 0x1000 (x<0), 0x10 (z<0), 0x100 (both >= 0); RoomObj_AreaMask ORs it over the footprint corners and Ground_FindFloor_8004D8E0 tests a point's bit against areaMask.
s32 RoomObj_QuadrantBit_80088A94(s16 arg0, s16 arg1) {
    if (arg0 < 0) {
        if (arg1 < 0) {
            return 1;
        }
        return 0x1000;
    }
    if (arg1 < 0) {
        return 0x10;
    }
    return 0x100;
}
