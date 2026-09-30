#include "ctx.h"

u8 *GameOver_NthString_801361D8(u8 *arg0, s32 arg1) {
    s32 var_v0;
    s32 var_v1;
    u8 *var_a0;

    var_a0 = arg0;
    var_v1 = 0;
    if (arg1 > 0) {
        do {
            if (*var_a0 == 0) {
                var_v1 += 1;
            }
            var_v0 = var_v1 < arg1;
            var_a0 += 1;
        } while (var_v0 != 0);
    }
    return var_a0;
}
