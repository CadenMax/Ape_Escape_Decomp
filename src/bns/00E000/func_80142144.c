#include "ctx.h"

extern s32 D_80142504_rc2Start;
extern s32 D_80142508_rc2Wait;

void func_80142144(s32 arg0) {
    D_80142508_rc2Wait = arg0;
    D_80142504_rc2Start = *(volatile u16 *)0x1F801120;
}
