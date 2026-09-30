#include "ctx.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2F08: byte memset used by the GPU reset.
void func_8010B4D4(s8 *arg0, s8 arg1, s32 arg2) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *var_a0 = arg1;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}
