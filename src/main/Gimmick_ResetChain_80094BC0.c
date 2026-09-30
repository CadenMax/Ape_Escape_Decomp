#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj[];

s32 Gimmick_ResetChain_80094BC0(s32 arg0);

s32 Gimmick_ResetChain_80094BC0(s32 arg0) {
    SpawnEntry *temp;

    if (arg0 < 0) {
        return 0;
    }
    temp = &D_800EC410_game.spawnEntries[arg0];
    temp->state = 0;
    temp->unk6 = (D_800EC2F8_playerFloorObj[0] == temp->roomObj);
    if (temp->type != 0xB) {
        return 0;
    }
    if (temp->unkA < 0) {
        return 0;
    }
    Gimmick_ResetChain_80094BC0(temp->unkA);
    return 0;
}
