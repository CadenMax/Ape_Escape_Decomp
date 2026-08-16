#include "ctx.h"

typedef struct {
    u8 pad[8];
    u8 unk8;
    u8 unk9;
} Struct_800E6A10;

extern Struct_800E6A10 D_800E6A10;

void func_80048A0C(void) {
    D_800E6A10.unk8 = 0;
    D_800E6A10.unk9 = 0;
}
