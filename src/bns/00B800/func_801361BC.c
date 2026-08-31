#include "ctx.h"

extern s32 D_80136B4C;
extern s32 func_80136244(void);
extern void func_80136698(void);
extern void func_8013684C(void);

s32 func_801361BC(void) {
    switch (D_80136B4C) {
    case 0:
        if (func_80136244() < 0) {
            return -1;
        }
        break;
    case 1:
        func_80136698();
        break;
    case 2:
        func_8013684C();
        break;
    }
    return 0;
}
