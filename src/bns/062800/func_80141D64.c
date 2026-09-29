#include "ctx.h"

typedef struct Unk80141D64 {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Unk80141D64;

extern s32 D_800EC2C8;
extern s16 func_80056C78(void *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 func_80141D64(Unk80141D64 *arg0) {
    s32 var_a0;
    s32 lim;
    s16 temp;

    temp = func_80056C78(arg0, 0, 0, 0);
    lim = D_800EC2C8;
    var_a0 = 0;
    if ((temp >= lim) && (arg0->unk28 < lim)) {
        var_a0 = Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x600) != 0;
    }
    return var_a0;
}
