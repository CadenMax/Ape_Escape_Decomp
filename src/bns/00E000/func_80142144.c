#include "ctx.h"

extern s32 D_80142504;
extern s32 D_80142508;

void func_80142144(s32 arg0) {
    D_80142508 = arg0;
    D_80142504 = *(volatile u16 *)0x1F801120;
}
