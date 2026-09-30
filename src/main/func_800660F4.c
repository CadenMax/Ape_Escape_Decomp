#include "ctx.h"

extern void Player_SetState_80064268(s32 arg0);
extern u16 D_800EC3D8;

// // Player action 39: in a zone of kind 1 (water), Player_SetState(0x49). Player_Update also calls it right after setting state 0x22 when Spike has no cookies left.
void func_800660F4(void) {
    if ((D_800EC3D8 >> 0xC) == 1) {
        Player_SetState_80064268(0x49);
    }
}
