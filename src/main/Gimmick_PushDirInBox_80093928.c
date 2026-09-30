#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 RoomObj_ContainsPoint_800909FC(SVECTOR *, s32, s32, s32);

s32 Gimmick_PushDirInBox_80093928(s16 arg0, SVECTOR *arg1, SVECTOR *arg2) {
    Player *p = &D_800EC2A0_player;

    if (RoomObj_ContainsPoint_800909FC(arg1, p->posX, p->posY, p->posZ) == 0) {
        return 0;
    }
    if (arg0 == 1) {
        arg2->vy = 0;
        arg2->vx = 0;
        arg2->vz = (arg1->vz < p->posZ) ? -0x1000 : 0x1000;
    } else {
        arg2->vy = 0;
        arg2->vz = 0;
        arg2->vx = (arg1->vx < p->posX) ? -0x1000 : 0x1000;
    }
    return 1;
}
