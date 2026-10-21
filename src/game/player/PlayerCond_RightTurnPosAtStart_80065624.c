#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;

// Player condition 51: when animFrame is the state's start frame + 1, the newest rightGesture is 0x10 (turning). No transition list uses it (RAM dump of the animation sets).
s32 PlayerCond_RightTurnPosAtStart_80065624(void) {
    u16 *ptr;

    ptr = *(u16 **)0x1F800048;
    if (D_800EC2A0_player.animFrame == ptr[(D_800EC2A0_player.state & 0x7F) * 4] + 1) {
        if (D_800E53E0_pad.rightGesture[D_800E53E0_pad.head] == 0x10) {
            return 1;
        }
    }

    return 0;
}
