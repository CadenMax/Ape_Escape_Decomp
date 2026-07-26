#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800B4D00;

extern Struct_800B4D00 *D_800B4D00;
extern s32 D_800B4D08[];

s32 func_80014334(s32 arg0) {
    s32 idx = arg0 & 0xFFFF;

    D_800B4D00->unk4 |= D_800B4D08[idx];
    return idx < 3;
}
