#include "ctx.h"

typedef struct Struct1F800000 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    u16 unk74;
} Struct1F800000;

#define SCRATCH ((Struct1F800000 *)0x1F800000)

s32 PlayerCond_StickBack_80064FBC(void) {
    s32 var_v1;

    var_v1 = 0;
    if ((s16) SCRATCH->unk74 < -0xB50) {
        var_v1 = SCRATCH->unk5C != 0;
    }
    return var_v1;
}
