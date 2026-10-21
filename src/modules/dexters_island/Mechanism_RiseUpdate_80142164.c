#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySE_800878D0(s32, RoomObj *);

s32 Mechanism_RiseUpdate_80142164(Mechanism *e) {
    RoomObj *obj;
    s16 val;
    s16 div;
    s16 state;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    switch (state) {
    // states 2 and 4 do nothing here; listing them shapes the compare tree (needed for the byte match)
    case 2:
    case 4:
        break;
    case 5:
        if (e->unk6 == 0) {
            Sound_PlaySE_800878D0(0xAD, obj);
        }

        val = e->unk6 + 0x20;
        e->unk6 = val;

        if (obj->sizeY < val) {
            e->unk6 = obj->sizeY;
            e->state = 1;
            e->unkA = 0x2000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }

            obj->flags |= 0x8000;
        } else {
            obj->y -= 0x20;
            div = obj->sizeY / 32;
            e->unkA += 0x2000 / div;
            if (e->unkA > 0x2000) {
                e->unkA = 0x2000;
            }
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = e->unkA;
        }
        break;
    }

    return 0;
}
