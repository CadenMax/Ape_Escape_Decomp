#include "ctx.h"

extern u8 D_800F5AC0;
extern void func_8008E0DC(void);
extern void func_8008E31C(void);

void func_8008E02C(void) {
    if (D_800F5AC0 != 0) {
        func_8008E0DC();
        func_8008E31C();
    }
}
