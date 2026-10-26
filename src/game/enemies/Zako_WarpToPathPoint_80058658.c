// Zako_WarpToPathPoint_80058658 - verified byte-identical
#include "ctx.h"
#include "zako.h"

void Zako_WarpToPathPoint_80058658(int z, int point)
{
    int p;

    point <<= 16;
    point >>= 13;
    p = *(int *)(z + 0x90);
    p += point;
    *(int *)(z + 0x24) = *(short *)p;
    *(int *)(z + 0x28) = *(short *)(p + 0x2);
    *(int *)(z + 0x2C) = *(short *)(p + 0x4);
}
