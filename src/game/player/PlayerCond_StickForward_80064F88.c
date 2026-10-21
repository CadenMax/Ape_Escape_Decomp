#include "ctx.h"

typedef struct Struct1F800000 {
    u8 unk0[0x5C];
    u16 leftState;                      // 0x5C copy of Pad.state.s.left: 0 idle, 2 / 4 / 8 by leftMag
    u16 unk5E[11];
    u16 leftFwd;                        // 0x74 copy of Pad.leftFwd (left stick along the facing; 0x1000 while blocked)
} Struct1F800000;

#define D_1F800000_scratchpad (*(Struct1F800000 *)0x1F800000)

s32 PlayerCond_StickForward_80064F88(void) {
    u16 temp;
    s32 ret;

    temp = D_1F800000_scratchpad.leftFwd;
    ret = 0;

    if ((s16) temp >= 0xB51) {
        ret = D_1F800000_scratchpad.leftState > 0;
    }

    return ret;
}
