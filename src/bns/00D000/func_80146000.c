#include "ctx.h"

extern s32 D_80146770;
extern s32 func_8014607C(void);
extern void func_80146500(void);

s32 func_80146000(void) {
    D_80146770 = 0;
    while (1) {
        switch (D_80146770) {
        case 0:
            if (func_8014607C() < 0) {
                return 0;
            }
            break;
        case 1:
            func_80146500();
            break;
        }
    }
}
