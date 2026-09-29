#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern u8 D_800B4E48[];

void func_8006C320(void) {
    Effect_Spawn_80069918(0x10C, D_800B4E48);
}
