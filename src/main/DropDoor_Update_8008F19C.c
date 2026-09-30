#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Gimmick_ActorInBox_8008EC38(RoomObj *, s16, s16 *);
extern void RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *);

s32 DropDoor_Update_8008F19C(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 3:
        if (Gimmick_ActorInBox_8008EC38(e, 1, &arg0->unkE) != 0) {
            arg0->state = 5;
        }
        break;
    case 5:
        arg0->unk6 += 0x20;
        if (arg0->unk6 == 0x80) {
            RoomObj_PlaySurfaceSE_8008EBC4(e);
        }
        if (arg0->unk6 > e->sizeY) {
            arg0->unk6 = e->sizeY;
            if (arg0->type == 1) {
                arg0->state = 0;
            } else {
                arg0->state = 1;
            }
            if (e->model >= 0) {
                D_800B4E24_roomModels[e->model].areaMask = 0;
            }
        } else {
            e->y -= 0x20;
            if (e->model >= 0) {
                D_800B4E24_roomModels[e->model].posY -= 0x20;
            }
        }
        break;
    case 0:
        if (Gimmick_ActorInBox_8008EC38(e, 1, &arg0->unkE) == 0) {
            arg0->state = 2;
            if (e->model >= 0) {
                D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
            }
        }
        break;
    case 2:
        arg0->unk6 -= 0x20;
        if (arg0->unk6 == (e->sizeY / 32 - 4) * 32) {
            RoomObj_PlaySurfaceSE_8008EBC4(e);
        }
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (arg0->type == 1) {
                arg0->state = 3;
            } else {
                arg0->state = 4;
            }
        } else {
            e->y += 0x20;
            if (e->model >= 0) {
                D_800B4E24_roomModels[e->model].posY += 0x20;
            }
        }
        break;
    case 1:
    case 4:
        break;
    }
    return 0;
}
