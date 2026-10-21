#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_SinkRiseUpdate_8014066C(Mechanism *se) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[se->roomObj];

    switch (se->state) {
    case 0:
        se->unk6 = se->unk6 + se->unkA;
        if ((s16) se->unk6 > 0x1000) {
            se->unk6 = 0;
            se->state = 1;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) se->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = se->unk6;
            }
        }
        break;
    case 1:
        se->unk6 = se->unk6 + 1;
        if (se->unkC < (s16) se->unk6) {
            se->unk6 = 0x1000;
            se->state = 2;
            Sound_PlaySEAt_80087AF8(0xAE, obj);
        }

        obj->sizeY = 0;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0x1000;
        }
        break;
    case 2:
        se->unk6 = se->unk6 - se->unkE;
        if ((s16) se->unk6 < 0) {
            se->unk6 = 0;
            se->state = 3;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) se->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = se->unk6;
            }
        }
        break;
    case 3:
        se->unk6 = se->unk6 + 1;
        if (se->unk10 < (s16) se->unk6) {
            se->unk6 = 0;
            se->state = 0;
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }

        obj->sizeY = obj->unk34;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0;
        }
        break;
    }

    return 0;
}
