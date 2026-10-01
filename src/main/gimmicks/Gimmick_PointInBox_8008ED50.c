#include "ctx.h"

typedef struct {
    int x, y, z;
} Position;

typedef struct {
    unsigned char pad0[8];
    short height;
    unsigned char padA[0x1A];
    short x, y, z;
} Bounds;

extern int abs(int);

int Gimmick_PointInBox_8008ED50(Position *position, Bounds *bounds, int unused, short *extent)
{
    if (extent[1] > abs(position->z - bounds->z)) {
        if (extent[0] > abs(position->x - bounds->x)) {
            if (position->y < bounds->y + bounds->height &&
                position->y > bounds->y - bounds->height) {
                return 1;
            }
        }
    }
    return 0;
}
