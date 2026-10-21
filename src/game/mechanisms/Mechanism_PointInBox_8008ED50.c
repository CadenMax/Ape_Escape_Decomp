#include "ctx.h"

typedef struct {
    int x, y, z;
} Position;

typedef struct {
    unsigned char pad0[8];
    short sizeY;                        // RoomObj.sizeY (the test spans baseY +- sizeY)
    unsigned char padA[0x1A];
    short baseX, baseY, baseZ;          // RoomObj.baseZ
} Bounds;

extern int abs(int);

int Mechanism_PointInBox_8008ED50(Position *position, Bounds *bounds, int unused, short *extent)
{
    if (extent[1] > abs(position->z - bounds->baseZ)) {
        if (extent[0] > abs(position->x - bounds->baseX)) {
            if (position->y < bounds->baseY + bounds->sizeY &&
                position->y > bounds->baseY - bounds->sizeY) {
                return 1;
            }
        }
    }

    return 0;
}
