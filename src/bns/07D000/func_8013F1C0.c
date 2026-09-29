#include "ctx.h"

typedef struct Unk8013F1C0 {
    u8 unk00[0xE0];
    u32 unkE0;
} Unk8013F1C0;

extern u16 D_800AE9D0;
extern void func_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Unk8013F1C0 *, s32);

void func_8013F1C0(Unk8013F1C0 *arg0) {
    u32 temp;

    if (!((arg0->unkE0 >> 2) & 1)) {
        func_80070BD0(&arg0->unk00[0x1C], 0, 0, 0x12C);
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (!((temp >> 8) & 0xF)) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
