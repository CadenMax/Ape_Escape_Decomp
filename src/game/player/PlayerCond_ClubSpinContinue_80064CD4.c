#include "ctx.h"

typedef struct Scratch {
    u8 pad[0x5E];
    u16 rightState;                     // 0x5E copy of Pad.state.s.right: 0 idle, 4 / 8 flick, 0x80 held, 0x10 / 0x20 spinning
    u16 unk60;
    u16 unk62[7];
    u16 rightFwd;                       // 0x70 copy of Pad.rightFwd (right stick along the facing; 0x1000 while blocked)
} Scratch;

extern s16 D_800F5224_clubSpinHold;

// Player condition 56: D_800F5224_clubSpinHold (set to 5 by action 18) nonzero, right stick spinning (class & 0x30), or rightFwd < 0xB50. The Stun Club spin states 0x8A/0x8B end (-> 0x8C/0x8D) on its negation.
s32 PlayerCond_ClubSpinContinue_80064CD4(void) {
    s32 ret;
    Scratch *p;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if ((D_800F5224_clubSpinHold != 0) || (p->rightState & 0x30) || ((s16)p->rightFwd < 0xB50)) {
        ret = 1;
    }

    return ret;
}
