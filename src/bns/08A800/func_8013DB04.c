#include "ctx.h"

typedef struct {
    u8 unk0[0x815C];
    u16 unk815C;
} Unk800EC410;

extern s16 D_800EC388;
extern u16 D_800AE9D0;
extern Unk800EC410 D_800EC410;
extern u8 D_800F5281;

extern void func_80083B78(s32, s32, s32, s32);

void func_8013DB04(s32 arg0) {
    s32 var_a2;
    u32 temp;

    var_a2 = 1;
    if (D_800EC388 >= 3) {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        if ((temp >> 8) & 1) {
            var_a2 = 6;
            if (D_800EC410.unk815C == D_800F5281) {
                var_a2 = 3;
            }
        }
    }
    func_80083B78(var_a2, arg0, 3, 0);
}
