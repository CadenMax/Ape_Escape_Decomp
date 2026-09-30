#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Gimmick_CarryLinked_80094C4C(s32 arg0, RoomObj *arg1, s16 *arg2);

s32 Gimmick_CarrierUpdate_80140938(SpawnEntry *arg0) {
    Gimmick_CarryLinked_80094C4C(arg0->unk8, &D_800EC410_game.roomObjs[arg0->roomObj], &arg0->unkE);
    return 0;
}
