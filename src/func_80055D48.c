#include "ctx.h"

typedef struct Struct80055D48 {
    s8 pad0[0x94];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Struct80055D48;

extern u16 D_800AE9D2;
extern void func_80055544(Struct80055D48 *, s16 *, s16, s16);

void func_80055D48(Struct80055D48 *arg0, s16 arg1, s16 arg2) {
    arg0->unk96 = 0;
    D_800AE9D2 = D_800AE9D2 * 5 + 1;
    arg0->unk94 = (u32)((D_800AE9D2 >> 8) * 3) / 32 - 12;
    D_800AE9D2 = D_800AE9D2 * 5 + 1;
    arg0->unk98 = (u32)((D_800AE9D2 >> 8) * 3) / 32 - 12;
    func_80055544(arg0, &arg0->unk94, arg1, arg2);
}
