#include "ctx.h"

extern char D_800A5F60_strCollisionDummyCheck[];
extern void printf(char *, ...);

s32 Collision_DummyCheck_800774F0(void *unused, s32 *p) {
    printf(D_800A5F60_strCollisionDummyCheck, p[1]);
    return 0;
}
