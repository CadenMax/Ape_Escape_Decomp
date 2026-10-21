#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj[];

s32 Mechanism_ChainRidden_80094B28(s32 idx) {
    Mechanism *e;
    s32 ret;

    if (idx >= 0) {
        e = &D_800EC410_game.mechanisms[idx];
        if (e->roomObj == D_800EC2F8_playerFloorObj[0]) {
            return 1;
        }

        // type 0xB: unkA is the next entry of the chain (-1 ends it)
        if (e->type == 0xB) {
            if (e->unkA >= 0) {
                ret = Mechanism_ChainRidden_80094B28(e->unkA);
                if (ret != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
