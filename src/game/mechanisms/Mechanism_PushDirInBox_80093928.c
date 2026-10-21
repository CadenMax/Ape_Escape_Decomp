#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 RoomObj_ContainsPoint_800909FC(SVECTOR *, s32, s32, s32);

s32 Mechanism_PushDirInBox_80093928(s16 axis, SVECTOR *box, SVECTOR *dir) {
    Player *p = &D_800EC2A0_player;

    if (RoomObj_ContainsPoint_800909FC(box, p->posX, p->posY, p->posZ) == 0) {
        return 0;
    }

    if (axis == 1) {
        dir->vy = 0;
        dir->vx = 0;
        dir->vz = (box->vz < p->posZ) ? -0x1000 : 0x1000;
    } else {
        dir->vy = 0;
        dir->vz = 0;
        dir->vx = (box->vx < p->posX) ? -0x1000 : 0x1000;
    }

    return 1;
}
