#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

extern u8 D_800B4E48[];
extern u8 D_800B1D08[];
extern u8 D_800EC300[];

// // Emitter D_800B1D08 and effect 0x116 at D_800B4E48. Called by Player_SetPush.
void func_8006CEFC(s32 a0, s32 a1, s32 a2) {
    func_800702E4(D_800B4E48, D_800B1D08, 1, 0, D_800EC300);
    Effect_Spawn_80069918(0x116, D_800B4E48);
}
