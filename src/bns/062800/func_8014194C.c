#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x8F];
    u8 unk8F;
} Obj;

extern void func_8006F2D4(void *, void *, u16);
extern u8 D_80145D48[];
extern u16 D_800EC410;

void func_8014194C(Obj *arg0) {
    s32 idx;

    idx = arg0->unk8F * 16;
    func_8006F2D4(&D_80145D48[idx], &D_80145D48[idx - 8], D_800EC410);
}
