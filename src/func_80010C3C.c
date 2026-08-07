#include "ctx.h"

typedef struct {
    s32 unk0[9];
} Struct24;

typedef struct {
    u8 pad[0x823C];
    Struct24 *unk823C;
} StructEC410;

extern StructEC410 D_800EC410;

s32 func_80010C3C(s32 arg0, s32 idx, Struct24 *dst) {
    *dst = D_800EC410.unk823C[idx];
    return 0;
}
