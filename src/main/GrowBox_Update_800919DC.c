#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void GrowBox_Apply_80091BD0(RoomObj *, SpawnEntry *);

s32 GrowBox_Update_800919DC(SpawnEntry *arg0) {
    RoomObj *item;
    s16 state;

    item = &D_800EC410_game.roomObjs[arg0->roomObj];
    state = arg0->state;
    switch (state) {
    case 0:
        break;
    case 1:
        if (arg0->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0x9B, item);
        }
        arg0->unk6 += arg0->unkA;
        if (arg0->unk6 > 0x1000) {
            arg0->unk6 = 0x1000;
            arg0->state = 2;
            Sound_PlaySEAt_80087AF8(0x9B, item);
        }
        break;
    case 2:
        arg0->unk6 -= arg0->unkE;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->state = 0;
        }
        break;
    }
    if (arg0->state != 0) {
        GrowBox_Apply_80091BD0(item, arg0);
    }
    return 0;
}
