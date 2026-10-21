#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj[];

s32 Mechanism_ResetChain_80094BC0(s32 arg0);

s32 Mechanism_ResetChain_80094BC0(s32 idx) {
    Mechanism *e;

    if (idx < 0) {
        return 0;
    }

    e = &D_800EC410_game.mechanisms[idx];
    e->state = 0;
    // unk6 = 1 if Spike stands on this entry's box; type 0xB: unkA is the next entry of the chain
    e->unk6 = (D_800EC2F8_playerFloorObj[0] == e->roomObj);

    if (e->type != 0xB) {
        return 0;
    }

    if (e->unkA < 0) {
        return 0;
    }

    Mechanism_ResetChain_80094BC0(e->unkA);
    return 0;
}
