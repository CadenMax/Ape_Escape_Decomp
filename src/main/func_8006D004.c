#include "ctx.h"

typedef struct {
    char unk0[8];
    u8 unk8;
    u8 unk9;
} Struct_800BAE50;

extern Struct_800BAE50 D_800BAE50;

// // D_800BAE50.unk8 = 0, unk9 = 0x10. Called by Gadget_Switch.
void func_8006D004(void) {
    D_800BAE50.unk8 = 0;
    D_800BAE50.unk9 = 0x10;
}
