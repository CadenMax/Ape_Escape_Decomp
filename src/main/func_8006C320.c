#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern u8 D_800B4E48[];

// // Effect 0x10C at D_800B4E48. Player_HandleContact on a hit whose sub-kind is not 0x100.
void func_8006C320(void) {
    Effect_Spawn_80069918(0x10C, D_800B4E48);
}
