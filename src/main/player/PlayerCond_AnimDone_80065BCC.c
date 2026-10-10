#include "ctx.h"
#include "player.h"

typedef struct {
    u16 start;                          // 0x00 first frame (PlayerAnimState.start)
    u16 end;                            // 0x02 last frame (PlayerAnimState.end)
    u16 unk4;
    u16 unk6;
} UnkStruct8;

extern Player D_800EC2A0_player;

// Player condition 30: the state's animation has passed its end (animFrame +0x5C, plus 1 while animFrac > 0,
// is past the state entry's end frame). Every state in the shared list has an AnimDone edge, the last one
// except in state 0x47; many gadget-list states have none.
s32 PlayerCond_AnimDone_80065BCC(void) {
    UnkStruct8 *base;
    s32 idx;
    s32 a1;
    s32 v0;
    s32 v1;

    a1 = 0 < D_800EC2A0_player.animFrac;
    idx = D_800EC2A0_player.state & 0x7F;
    base = *(UnkStruct8 **)0x1F800048;
    v0 = D_800EC2A0_player.animFrame;
    v1 = base[idx].end;
    return v1 < (v0 + a1);
}
