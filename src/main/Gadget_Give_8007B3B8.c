#include "ctx.h"

typedef struct {
    char pad[0xA4];
    s32 unkA4;
} UnkStruct_800F51E0;

extern UnkStruct_800F51E0 D_800F51E0_gadgets;

void Gadget_Give_8007B3B8(s32 arg0) {
    D_800F51E0_gadgets.unkA4 = D_800F51E0_gadgets.unkA4 | arg0;
}
