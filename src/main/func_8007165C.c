#include "ctx.h"

extern u8 D_800BBE59;
extern s32 func_8008E01C(void);

s32 func_8007165C(void) {
    s32 temp;

    if (D_800BBE59 == 2) {
        temp = func_8008E01C();
        if (temp == 0) {
            return 1;
        }
    }
    return 0;
}
