#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s32 Gimmick_ActorInBox_8008EC38(RoomObj *, s16, s16 *);
extern void SwingDoor_SetModelAngle_8008F3E8(SpawnEntry *, s16);
extern void RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *);
extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);

s32 SwingDoor_Update_8008E9EC(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 3:
        if (Gimmick_ActorInBox_8008EC38(e, 0, &arg0->unkE) != 0) {
            e->flags |= 0x8000;
            arg0->state = 5;
        }
        break;
    case 5:
        SwingDoor_SetModelAngle_8008F3E8(arg0, e->model);
        arg0->unk6 += 0x20;
        if (arg0->unk6 == 0xC0) {
            RoomObj_PlaySurfaceSE_8008EBC4(e);
        }
        if (arg0->unk6 > 0x400) {
            SwingDoor_RotateBox_8008EDDC(e, arg0->unk8, 2);
            if (arg0->type == 1) {
                arg0->state = 0;
            } else {
                arg0->state = 1;
            }
        }
        break;
    case 0:
        if (Gimmick_ActorInBox_8008EC38(e, 0, &arg0->unkE) == 0) {
            e->flags |= 0x8000;
            arg0->state = 2;
        }
        break;
    case 2:
        SwingDoor_SetModelAngle_8008F3E8(arg0, e->model);
        arg0->unk6 -= 0x20;
        if (arg0->unk6 == 0x340) {
            RoomObj_PlaySurfaceSE_8008EBC4(e);
        }
        if (arg0->unk6 < 0) {
            SwingDoor_RotateBox_8008EDDC(e, arg0->unk8, 5);
            if (arg0->type == 1) {
                arg0->state = 3;
            } else {
                arg0->state = 4;
            }
            arg0->unk6 = 0;
            e->flags &= 0x7FFF;
        }
        break;
    case 1:
    case 4:
        break;
    }
    return 0;
}
