#include "ctx.h"

typedef struct Unk800EC410 {
    u8 unk0[0x15C];
    u16 unk15C;
} Unk800EC410;

extern s16 D_800EC388;
extern u16 D_800AE9D0;
extern u8 D_800EC410[];
extern u8 D_800F5281;
extern void func_80083B78(s32, s32, s32, s32);

void func_8013D078(s32 arg0) {
    s32 var_a2;
    u16 temp;
    u8 *p;

    var_a2 = 1;
    if (D_800EC388 >= 3) {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        if ((temp >> 8) & 1) {
            var_a2 = 6;
            p = D_800EC410;
            p += 0x8000;
            if (((Unk800EC410 *)p)->unk15C == D_800F5281) {
                var_a2 = 3;
            }
        }
    }
    func_80083B78(var_a2, arg0, 3, 0);
}
