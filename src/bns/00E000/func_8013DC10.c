#include "ctx.h"
extern s16 D_800E3940;
extern void func_8013E24C(s32);
extern void func_8013CD3C(s32,s32);
s32 func_8013DC10(void) {
    switch ((s16)(D_800E3940 + 8)) {
    case 8: func_8013E24C(0); func_8013CD3C(0x26,0); break;
    case 4: func_8013E24C(-4); func_8013CD3C(0x17,0); break;
    case 1: func_8013CD3C(0x12,0); break;
    case 6:
    case 7: func_8013CD3C(0x2E,0); break;
    case 0:
    case 2:
    case 3:
    case 5:
    case 9: break;
    }
    return 0;
}
