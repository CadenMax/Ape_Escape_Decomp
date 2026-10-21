#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s32 Mechanism_ActorInBox_8008EC38(RoomObj *, s16, s16 *);
extern void SwingDoor_SetModelAngle_8008F3E8(Mechanism *, s16);
extern void RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *);
extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);

s32 SwingDoor_Update_8008E9EC(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // type 1 states: 3 at rest, waits for an actor in the unkE/unk10 area; 5 swinging (unk6 += 0x20); 0 swung, waits for the area to empty; 2 swinging back. Other types: 4 at rest, 1 swung; Mechanism_Trigger_8008FD10 type 101 moves them
    switch (e->state) {
    case 3:
        if (Mechanism_ActorInBox_8008EC38(obj, 0, &e->unkE) != 0) {
            obj->flags |= 0x8000;
            e->state = 5;
        }
        break;
    case 5:
        SwingDoor_SetModelAngle_8008F3E8(e, obj->model);
        e->unk6 += 0x20;
        if (e->unk6 == 0xC0) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 > 0x400) {
            SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 2);

            if (e->type == 1) {
                e->state = 0;
            } else {
                e->state = 1;
            }
        }
        break;
    case 0:
        if (Mechanism_ActorInBox_8008EC38(obj, 0, &e->unkE) == 0) {
            obj->flags |= 0x8000;
            e->state = 2;
        }
        break;
    case 2:
        SwingDoor_SetModelAngle_8008F3E8(e, obj->model);
        e->unk6 -= 0x20;
        if (e->unk6 == 0x340) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 < 0) {
            SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 5);

            if (e->type == 1) {
                e->state = 3;
            } else {
                e->state = 4;
            }

            e->unk6 = 0;
            obj->flags &= 0x7FFF;
        }
        break;
    case 1:
    case 4:
        break;
    }

    return 0;
}
