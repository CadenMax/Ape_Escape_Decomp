#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 pad[0x145];
    u8 unk149;
} StructBD10;

extern StructBD10 D_800BBD10;

void func_80071600(void) {
    D_800BBD10.unk0 = 0;
    D_800BBD10.unk149 = 0;
}
