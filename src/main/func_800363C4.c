#include "ctx.h"

typedef struct {
    char pad[0x9A];
    s16 unk9A;
    char pad2[0x248 - 0x9A - 2];
    u32 unk248;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);

void func_800363C4(void) {
    Struct800B4DC8 *temp_s0;

    temp_s0 = D_800B4DC8_curMonkey;
    func_80033240(1);
    temp_s0->unk9A = 0;
    temp_s0->unk248 = temp_s0->unk248 | 0x80000;
}
