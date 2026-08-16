#include "ctx.h"

extern s32 D_800BF050;
extern void func_8008658C(void *arg);

void func_80082E10(void) {
    D_800BF050 = 0;
    func_8008658C((s8 *)&D_800BF050 + 4);
}
