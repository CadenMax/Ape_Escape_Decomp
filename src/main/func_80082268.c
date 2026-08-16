#include "ctx.h"

extern void func_8005DEBC(void);
extern void func_8007A1E0(s32);
extern s32 func_8007FAB0(void);
extern s8 D_800BF034;
extern s8 D_800EC392;

s32 func_80082268(void) {
    if (D_800BF034 != 0) {
        if (D_800BF034 == 1) {
            func_8005DEBC();
            func_8007A1E0(D_800EC392);
            return func_8007FAB0();
        }
        return 0;
    }
    return 0;
}
