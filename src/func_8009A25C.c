#include "ctx.h"

typedef struct {
    u8 pad[0x7A];
    u8 unk7A;
    u8 pad2[0x1CD];
    u32 unk248;
} Obj;

s32 func_8009A25C(Obj *arg0) {
    s32 var_a1;

    var_a1 = 0;
    if (arg0->unk7A == 4) {
        var_a1 = (arg0->unk248 >> 18) & 1;
    }
    return var_a1;
}
