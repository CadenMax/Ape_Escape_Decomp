#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2CC_playerPosZ;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 Mechanism_PlayerNearBase_801426D4(RoomObj *, s16 *);

s32 Mechanism_ProximityRiseUpdate_801423F8(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        if (Mechanism_PlayerNearBase_801426D4(obj, &e->unkE) != 0) {
            e->state = 1;
            e->unk6 = 0;
        }
        break;
    case 1:
    case 5:
        if (e->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }

        e->unk6 += 0x40;
        if (obj->sizeY < e->unk6) {
            e->unk6 = obj->sizeY;
            e->unk8 = 0x2000;

            if (e->state == 5) {
                e->state = 6;
            } else {
                e->state = 2;
            }

            if (obj->model < 0) {
                break;
            }

            D_800B4E24_roomModels[obj->model].areaMask = 0;
        } else {
            obj->y -= 0x40;
            e->unk8 += 0x2000 / (obj->sizeY / 64);
            if (e->unk8 > 0x2000) {
                e->unk8 = 0x2000;
            }
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = e->unk8;
        }
        break;
    case 2:
        if (Mechanism_PlayerNearBase_801426D4(obj, &e->unkE) == 0) {
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            e->state = 3;
        }
        break;
    case 3:
        if (e->unk6 == obj->sizeY) {
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }

        e->unk6 -= 0x40;
        if (e->unk6 < 0) {
            e->unk6 = 0;

            if (obj->z < D_800EC2CC_playerPosZ) {
                e->state = 4;
            } else {
                e->state = 0;
            }
        } else {
            obj->y += 0x40;
            e->unk8 -= 0x2000 / (obj->sizeY / 64);
            if (e->unk8 < 0) {
                e->unk8 = 0;
            }
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = e->unk8;
        }
        break;
    case 4:
    case 6:
        break;
    }

    return 0;
}
