#include "ctx.h"
extern s32 D_80137830;
extern s32 func_80136D00(void);
extern void func_80136F6C(void);
s32 func_80136C5C(void) {
    switch (D_80137830) {
    case 0:
        if (func_80136D00() < 0) return -1;
        break;
    case 1: return -3;
    case 2: return -6;
    case 4: func_80136F6C(); return 0;
    case 5: return -4;
    case 6: return -5;
    case 8: return -8;
    case 9: return -10;
    case 3:
    case 7: break;
    }
    return 0;
}
