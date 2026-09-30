#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj[];

s32 Gimmick_ChainRidden_80094B28(s32 arg0) {
    SpawnEntry *temp;
    s32 ret;

    if (arg0 >= 0) {
        temp = &D_800EC410_game.spawnEntries[arg0];
        if (temp->roomObj == D_800EC2F8_playerFloorObj[0]) {
            return 1;
        }
        if (temp->type == 0xB) {
            if (temp->unkA >= 0) {
                ret = Gimmick_ChainRidden_80094B28(temp->unkA);
                if (ret != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
