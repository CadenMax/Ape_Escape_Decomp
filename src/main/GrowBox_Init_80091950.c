#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void GrowBox_Apply_80091BD0(RoomObj *, SpawnEntry *);

s32 GrowBox_Init_80091950(SpawnEntry *arg0) {
    RoomObj *temp;

    temp = &D_800EC410_game.roomObjs[arg0->roomObj];
    temp->flags = (temp->flags & 0xFFF0) | 1;
    arg0->state = 0;
    arg0->unk6 = 0;
    temp->unk32 = temp->sizeX;
    temp->unk34 = temp->sizeY;
    temp->unk36 = temp->sizeZ;
    if (temp->model >= 0) {
        GrowBox_Apply_80091BD0(temp, arg0);
    }
    return 0;
}
