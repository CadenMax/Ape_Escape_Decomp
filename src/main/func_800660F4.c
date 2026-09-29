#include "ctx.h"

extern void Player_SetState_80064268(s32 arg0);
extern u16 D_800EC3D8;

void func_800660F4(void) {
    if ((D_800EC3D8 >> 0xC) == 1) {
        Player_SetState_80064268(0x49);
    }
}
