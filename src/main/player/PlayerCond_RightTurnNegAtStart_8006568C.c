#include "ctx.h"
#include "pad.h"
#include "player.h"

typedef struct {
    u16 start;                          // 0x00 first frame (PlayerAnimState.start)
    u16 unk2;
    u32 unk4;
} StructEntry8;

extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;

// Player condition 52: on the first frame of the state's animation, the newest rightGesture is 0x20. Not used by the lists in the player data.
s32 PlayerCond_RightTurnNegAtStart_8006568C(void) {
    StructEntry8 *tbl;
    Pad *p;

    tbl = *(StructEntry8 **)0x1F800048;
    if (D_800EC2A0_player.animFrame == tbl[D_800EC2A0_player.state & 0x7F].start + 1) {
        p = &D_800E53E0_pad;
        if (p->rightGesture[p->head] == 0x20) {
            return 1;
        }
    }
    return 0;
}
