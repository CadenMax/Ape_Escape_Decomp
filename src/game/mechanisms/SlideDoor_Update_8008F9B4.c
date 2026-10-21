#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 SlideDoor_Move_8008FBB0(RoomObj *, s16, s16);
extern s32 Mechanism_ActorInBox_8008EC38(RoomObj *, s32, s16 *);
extern void RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *);

s32 SlideDoor_Update_8008F9B4(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // type 1 states: 3 at rest, waits for an actor in the unkE/unk10 area; 5 sliding (unk6 += 0x20 up to unk12); 0 slid, waits for the area to empty; 2 sliding back. Other types: 4 at rest, 1 slid, and this handler never leaves 1/4
    switch (e->state) {
    case 3:
        if (Mechanism_ActorInBox_8008EC38(obj, 2, &e->unkE) != 0) {
            e->state = 5;
        }
        break;
    case 5:
        e->unk6 += 0x20;
        if (e->unk6 == 0x40) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 > e->unk12) {
            e->unk6 = e->unk12;

            if (e->type == 1) {
                e->state = 0;
            } else {
                e->state = 1;
            }

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        } else {
            SlideDoor_Move_8008FBB0(obj, e->unk8, 0x20);
        }
        break;
    case 0:
        if (Mechanism_ActorInBox_8008EC38(obj, 2, &e->unkE) == 0) {
            e->state = 2;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
        break;
    case 2:
        e->unk6 -= 0x20;
        if (e->unk6 == (e->unk12 / 32 - 2) * 32) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 < 0) {
            e->unk6 = 0;

            if (e->type == 1) {
                e->state = 3;
            } else {
                e->state = 4;
            }
        } else {
            SlideDoor_Move_8008FBB0(obj, e->unk8, -0x20);
        }
        break;
    case 1:
    case 4:
        break;
    }

    return 0;
}
