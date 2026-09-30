#include "ctx.h"

void Cutscene_ClearWords_8013AB38(s32 *arg0, s32 arg1) {
    s32 *var_a0;
    s32 temp_a1;
    s32 var_v1;

    var_a0 = arg0;
    temp_a1 = arg1 >> 2;
    var_v1 = 0;
    if (temp_a1 > 0) {
        do {
            *var_a0 = 0;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < temp_a1);
    }
}
