#include "ctx.h"

typedef struct {
    short x, y, z;
    short width, height, depth;
} Bounds;

int func_800909FC(Bounds *bounds, int x, int y, int z)
{
    if (x <= bounds->x + bounds->width &&
        x >= bounds->x - bounds->width &&
        z <= bounds->z + bounds->depth &&
        z >= bounds->z - bounds->depth &&
        y >= bounds->y - bounds->height &&
        y <= bounds->y) {
        return 1;
    }
    return 0;
}
