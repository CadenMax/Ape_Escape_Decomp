#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} EntA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_PathChainInit_8013DA34(EntA *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->unk4;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->unk2 = e->unk14;
    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }
    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }
        obj->flags = (obj->flags & 0xFFF0) | 2;
    }
    return 0;
}
