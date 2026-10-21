#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);

s32 Mechanism_SinkBlockUpdate_8013DFAC(Mechanism *e) {
    RoomObj *obj;
    s16 depth;
    s32 model;
    s32 model2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        if (D_800EC2A0_player.posX >= obj->x - obj->sizeX &&
            obj->x + obj->sizeX >= D_800EC2A0_player.posX &&
            D_800EC2A0_player.posZ >= obj->z - obj->sizeZ &&
            obj->z + obj->sizeZ >= D_800EC2A0_player.posZ &&
            D_800EC2A0_player.posY >= obj->y - obj->sizeY &&
            obj->y >= D_800EC2A0_player.posY) {
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
            }
        }
        break;
    case 1:
        if (e->unk6 >= e->unkE) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
        }

        depth = (s16)(e->unk6 + 0x20);
        e->unk6 = depth;

        if (e->unk10 < depth) {
            e->state = 2;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
            }

            obj->kind = obj->kind & 0xF0FF;
        } else {
            model2 = obj->model;
            obj->y = (s16)(obj->y + 0x20);

            if (model2 >= 0) {
                D_800B4E24_roomModels[model2].posY += 0x20;
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}
