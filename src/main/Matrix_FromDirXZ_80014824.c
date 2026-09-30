#include "ctx.h"

void Matrix_FromDirXZ_80014824(u16 *arg0, u16 *arg1) {
    u16 temp;
    u16 temp2;

    temp = -arg0[2];
    arg1[8] = temp;
    arg1[0] = temp;
    arg1[2] = -arg0[0];
    temp2 = arg0[0];
    arg1[4] = 0x1000;
    arg1[7] = 0;
    arg1[5] = 0;
    arg1[3] = 0;
    arg1[1] = 0;
    arg1[6] = temp2;
}
