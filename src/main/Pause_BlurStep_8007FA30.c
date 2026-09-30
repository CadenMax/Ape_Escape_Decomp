#include "ctx.h"

typedef struct UnkBF038 {
    s32 unk0;
    s32 unk4;
} UnkBF038;

extern UnkBF038 D_800BF038_pauseBlur;
extern void Pause_BlurRow_8007F954(s32);

void Pause_BlurStep_8007FA30(void) {
    s32 var_s0;
    s32 var_s1;

    if (D_800BF038_pauseBlur.unk0 == 0) {
        var_s0 = D_800BF038_pauseBlur.unk4;
        var_s1 = 1;
        if (var_s0 >= 4) {
            var_s1 = var_s0 - 4;
        }
        while (var_s0 >= var_s1) {
            Pause_BlurRow_8007F954(var_s0);
            var_s0 -= 1;
        }
        D_800BF038_pauseBlur.unk4 = var_s1;
        if (var_s1 == 1) {
            D_800BF038_pauseBlur.unk0 = var_s1;
        }
    }
}
