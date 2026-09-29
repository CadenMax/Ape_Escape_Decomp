#include "ctx.h"

extern u8 D_800E6990_cameraCtl[];

void func_80046998(u8 arg0, u8 arg1, u8 arg2) {
    D_800E6990_cameraCtl[0x3A] = arg0;
    D_800E6990_cameraCtl[0x3B] = arg1;
    D_800E6990_cameraCtl[0x3C] = arg2;
}
