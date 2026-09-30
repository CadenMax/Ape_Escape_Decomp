#include "ctx.h"

extern s16 D_800B395C[];
extern u32 D_800DFE8C_trainingDone;

s32 Training_Pending_8009789C(s32 arg0) {
    s32 i;

    for (i = 0; D_800B395C[i] >= 0; i++) {
        if (D_800B395C[i] == arg0 && !(D_800DFE8C_trainingDone & (1 << i))) {
            return 1;
        }
    }
    return 0;
}
