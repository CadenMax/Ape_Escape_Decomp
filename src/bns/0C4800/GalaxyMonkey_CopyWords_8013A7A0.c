#include "ctx.h"

void GalaxyMonkey_CopyWords_8013A7A0(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 *var_a0;
    s32 *var_a1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_a2 = (s32) (arg2 + 3) >> 2;
    var_v1 = 0;
    if (temp_a2 > 0) {
        do {
            temp_v0 = *var_a1;
            var_a1 += 1;
            var_v1 += 1;
            *var_a0 = temp_v0;
            var_a0 += 1;
        } while (var_v1 < temp_a2);
    }
}
