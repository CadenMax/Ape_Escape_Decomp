#include "ctx.h"

extern char D_800A5F60[];
extern void func_800A3800(char *, ...);

s32 Collision_DummyCheck_800774F0(void *unused, s32 *p) {
    func_800A3800(D_800A5F60, p[1]);
    return 0;
}
