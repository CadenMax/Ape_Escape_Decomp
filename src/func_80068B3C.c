#include "ctx.h"

extern void func_80068A50(void);
extern void func_8006C98C(void);
extern s16 D_800EC3A0;

void func_80068B3C(void) {
    func_80068A50();
    if (D_800EC3A0 < 0x1E) {
        func_8006C98C();
    }
}
