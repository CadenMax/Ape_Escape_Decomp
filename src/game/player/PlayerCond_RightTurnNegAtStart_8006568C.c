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

// Player condition 52: when animFrame is the state's start frame + 1, the newest rightGesture is 0x20. No transition list uses it (RAM dump of the animation sets).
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
