#include "ctx.h"

extern s32 D_800E3950;
extern void func_800125B8(void);
extern void func_8002E540(s32);

void func_8001256C(void) {
    while (D_800E3950 != 0) {
        func_800125B8();
        func_8002E540(2);
    }
}
