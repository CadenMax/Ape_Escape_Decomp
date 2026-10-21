#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Mechanism_PathChainStart_8013DC70(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_PathChainUpdate_8013DAFC(Mechanism *e) {
    RoomObj *obj;
    s32 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        if (e->unkA == 1 && obj->contact >= 0) {
            obj->flags = (obj->flags & 0xFFF0) | 2;

            if (e->unk8 == 0) {
                model = obj->model;
                if (model >= 0) {
                    D_800B4E24_roomModels[model].areaMask = 0xFFFF;
                }
            }

            e->state = 2;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case 1:
        if (obj->unk32 >= e->unkC * 2) {
            e->state = 2;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case 2:
        if (obj->unk32 >= e->unk10 * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;

            if (e->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(e->unk12, obj);
            }

            e->state = 3;
        }
        break;
    }

    return 0;
}
