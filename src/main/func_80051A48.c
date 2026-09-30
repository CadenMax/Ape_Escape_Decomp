#include "ctx.h"
#include "zako.h"

extern void Model_PoseBones_800157A0(void *, s32);
extern void func_800518CC(void *);
extern void func_800516F8(void *);
extern void func_80051760(void *);

void func_80051A48(Zako *arg0) {
    if (((arg0->flags.w >> 13) & 1) && (arg0->size != 0)) {
        func_800518CC(arg0);
        Model_PoseBones_800157A0(arg0, 3);
        func_800516F8(arg0);
    }
    if (arg0->unk70 != 0xFFFF) {
        func_80051760(arg0);
    }
}
