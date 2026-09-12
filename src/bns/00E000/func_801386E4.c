#include "ctx.h"
extern s16 D_800E3940;
extern void func_8013784C(s32,s32);
s32 func_801386E4(void) {
    switch ((s16)(D_800E3940 + 8)) {
    case 8: func_8013784C(1,5); break;
    case 1: func_8013784C(2,0); break;
    case 6:
    case 7: func_8013784C(0x2D,0); break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9: break;
    }
    return 0;
}
