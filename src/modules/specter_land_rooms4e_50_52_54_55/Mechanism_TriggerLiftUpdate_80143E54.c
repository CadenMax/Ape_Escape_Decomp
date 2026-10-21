#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, s16 *);

// The loop is started as SE 0xC1 but stopped as SE 0xBF.
s32 Mechanism_TriggerLiftUpdate_80143E54(Mechanism *e) {
    RoomObj *obj;
    s16 mode;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    mode = e->state;
    switch (mode) {
    case 0:
        break;
    case 1:
        obj->y -= e->unkC;
        if (obj->y < obj->baseY + e->unkA) {
            obj->y = obj->baseY + e->unkA;

            if (e->unk16 >= 0) {
                Sound_PlaySEAt_80087AF8(0xC1, obj);
                Sound_StopSE_80088144(0xBF, e->unk16);
                e->unk16 = -1;
            }
        } else if (e->unk16 < 0) {
            e->unk16 = Sound_PlayLooped_800879B8(0, 0xC1);
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = obj->y;
        }

        if (e->unk8 >= 0) {
            Mechanism_CarryLinked_80094C4C(e->unk8, obj, &e->unk10);
        }
        break;
    case 2:
        obj->y += e->unkE;
        if (obj->baseY < obj->y) {
            obj->y = obj->baseY;

            if (e->unk16 >= 0) {
                Sound_PlaySEAt_80087AF8(0xC1, obj);
                Sound_StopSE_80088144(0xBF, e->unk16);
                e->unk16 = -1;
            }
        } else if (e->unk16 < 0) {
            e->unk16 = Sound_PlayLooped_800879B8(0, 0xC1);
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = obj->y;
        }

        if (e->unk8 >= 0) {
            Mechanism_CarryLinked_80094C4C(e->unk8, obj, &e->unk10);
        }
        break;
    }

    return 0;
}
