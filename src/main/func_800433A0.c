#include "ctx.h"

typedef struct Struct_800B4DF0 {
    s32 unk0;
    s32 *unk4;
} Struct_800B4DF0;

extern Struct_800B4DF0 D_800B4DF0;

void func_800433A0(s32 *arg0) {
    s32 temp;

    if (arg0 == 0) {
        D_800B4DF0.unk0 = 0;
        return;
    }
    temp = *arg0;
    D_800B4DF0.unk4 = arg0 + 1;
    D_800B4DF0.unk0 = temp;
}
