#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);

s32 Gimmick_SinkBlockUpdate_8013DFAC(SpawnEntry *arg0) {
    RoomObj *obj;
    s16 tmp;
    s32 idx;
    s32 idx2;

    obj = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (D_800EC2A0_player.posX >= obj->x - obj->sizeX &&
            obj->x + obj->sizeX >= D_800EC2A0_player.posX &&
            D_800EC2A0_player.posZ >= obj->z - obj->sizeZ &&
            obj->z + obj->sizeZ >= D_800EC2A0_player.posZ &&
            D_800EC2A0_player.posY >= obj->y - obj->sizeY &&
            obj->y >= D_800EC2A0_player.posY) {
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0;
            }
        }
        break;
    case 1:
        if (arg0->unk6 >= arg0->unkE) {
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        }
        tmp = (s16)(arg0->unk6 + 0x20);
        arg0->unk6 = tmp;
        if (arg0->unk10 < tmp) {
            arg0->state = 2;
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0;
            }
            obj->kind = obj->kind & 0xF0FF;
        } else {
            idx2 = obj->model;
            obj->y = (s16)(obj->y + 0x20);
            if (idx2 >= 0) {
                D_800B4E24_roomModels[idx2].posY += 0x20;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
