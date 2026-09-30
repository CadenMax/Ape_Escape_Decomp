#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void GrowBox_Apply_80091BD0(RoomObj *, SpawnEntry *);

s32 GrowBox_UpdateHold_80091AF8(SpawnEntry *arg0) {
    RoomObj *item;
    s16 temp;

    item = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        break;
    case 1:
        temp = arg0->unk6 + arg0->unkA;
        arg0->unk6 = temp;
        if (temp > 0x1000) {
            arg0->unk6 = 0x1000;
        }
        break;
    case 2:
        temp = arg0->unk6 - arg0->unkE;
        arg0->unk6 = temp;
        if (temp < 0) {
            arg0->unk6 = 0;
        }
        break;
    }
    if (arg0->state != 0) {
        GrowBox_Apply_80091BD0(item, arg0);
    }
    return 0;
}
