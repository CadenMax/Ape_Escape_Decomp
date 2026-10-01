#include "ctx.h"

void Matrix_FromDirXZ_80014824(u16 *dir, u16 *m) {
    u16 temp;
    u16 temp2;

    temp = -dir[2];
    m[8] = temp;
    m[0] = temp;
    m[2] = -dir[0];
    temp2 = dir[0];
    m[4] = 0x1000;
    m[7] = 0;
    m[5] = 0;
    m[3] = 0;
    m[1] = 0;
    m[6] = temp2;
}
