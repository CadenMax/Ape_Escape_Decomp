#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void StageObj_Place_8009B658(s32, s32, s32, SpawnEntry *);

s32 StageObjSpawn_Init_80090FEC(SpawnEntry *arg0) {
    RoomObj *temp;

    temp = &D_800EC410_game.roomObjs[arg0->roomObj];
    temp->areaMask = 0x1111;
    temp->flags = (temp->flags & 0xFFF0) | 1;
    arg0->state = 0;
    arg0->unk6 = 0;
    StageObj_Place_8009B658(arg0->unk8, arg0->roomObj, arg0->unkA, arg0);
    return 0;
}
