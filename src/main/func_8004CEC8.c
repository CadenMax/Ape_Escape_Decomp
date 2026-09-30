#include "ctx.h"

extern u8 D_800AF210;

// sets D_800AF210, the frame count of the func_8004CED4 screen effect
void func_8004CEC8(u8 arg0) {
    D_800AF210 = arg0;
}
