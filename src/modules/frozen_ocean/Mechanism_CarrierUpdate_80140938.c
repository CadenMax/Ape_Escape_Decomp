#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Mechanism_CarryLinked_80094C4C(s32 arg0, RoomObj *arg1, s16 *arg2);

s32 Mechanism_CarrierUpdate_80140938(Mechanism *e) {
    Mechanism_CarryLinked_80094C4C(e->unk8, &D_800EC410_game.roomObjs[e->roomObj], &e->unkE);
    return 0;
}
