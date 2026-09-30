#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Gimmick_MoverPathStep_8013D94C(RoomObj *);

s32 Gimmick_StepPathLiftInit_8013D620(SpawnEntry *arg0) {
    RoomObj *temp_s0;

    temp_s0 = &D_800EC410_game.roomObjs[arg0->roomObj];
    temp_s0->flags = (u16) ((temp_s0->flags & 0xFFF0) | 1);
    arg0->state = 0;
    arg0->unk6 = 0;
    if (temp_s0->unk32 < ((arg0->unkA * 2) + 1)) {
        do {
            Gimmick_MoverPathStep_8013D94C(temp_s0);
        } while (temp_s0->unk32 < ((arg0->unkA * 2) + 1));
    }
    return 0;
}
