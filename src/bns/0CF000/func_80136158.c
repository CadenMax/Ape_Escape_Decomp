#include "ctx.h"

typedef struct Prim {
    u32 unk0;
} Prim;

extern void func_801363A4(Prim *, u32);

void func_80136158(Prim *arg0, s32 arg1) {
    if (arg1 & 1) {
        arg0->unk0 &= 0xF7FFFFFF;
    } else {
        arg0->unk0 |= 0x08000000;
    }
    if (arg1 & 2) {
        arg0->unk0 |= 0x02000000;
    } else {
        arg0->unk0 &= 0xFDFFFFFF;
    }
    func_801363A4(arg0, *(u16 *) arg0);
}
