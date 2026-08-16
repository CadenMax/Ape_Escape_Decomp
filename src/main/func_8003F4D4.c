#include "ctx.h"

extern s32 func_80033A5C(void);
extern s32 func_80032E50(void);
extern void func_80036320(void);
extern void func_80037928(void);

void func_8003F4D4(void) {
    u16 value;

    if (func_80033A5C() == 0) {
        value = func_80032E50();
        if ((u16)(value % 6) == 0) {
            func_80036320();
        } else {
            func_80037928();
        }
    }
}
