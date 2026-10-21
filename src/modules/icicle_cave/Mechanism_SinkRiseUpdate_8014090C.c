#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_SinkRiseUpdate_8014090C(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        e->unk6 = e->unk6 + e->unkA;
        if ((s16) e->unk6 > 0x1000) {
            e->unk6 = 0;
            e->state = 1;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) e->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = e->unk6;
            }
        }
        break;
    case 1:
        e->unk6 = e->unk6 + 1;
        if (e->unkC < (s16) e->unk6) {
            e->unk6 = 0x1000;
            e->state = 2;
            Sound_PlaySEAt_80087AF8(0xB4, obj);
        }

        obj->sizeY = 0;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0x1000;
        }
        break;
    case 2:
        e->unk6 = e->unk6 - e->unkE;
        if ((s16) e->unk6 < 0) {
            e->unk6 = 0;
            e->state = 3;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) e->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = e->unk6;
            }
        }
        break;
    case 3:
        e->unk6 = e->unk6 + 1;
        if (e->unk10 < (s16) e->unk6) {
            e->unk6 = 0;
            e->state = 0;
            Sound_PlaySEAt_80087AF8(0xB5, obj);
        }

        obj->sizeY = obj->unk34;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0;
        }
        break;
    case 4:
        break;
    }

    return 0;
}
