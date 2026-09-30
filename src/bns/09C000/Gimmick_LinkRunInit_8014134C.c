#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Glob {
/* 0x000 */ u8 pad0[0x214];
/* 0x214 */ RoomObj *unk214;
/* 0x218 */ u8 pad218[0x228 - 0x218];
/* 0x228 */ SpawnEntry *unk228;
} Glob;

extern Game D_800EC410_game;
extern Glob D_800F4410_gameHi;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_LinkRunInit_8014134C(SpawnEntry *arg0) {
    RoomObj *obj;
    SpawnEntry *n;
    s32 idx;
    s16 e;

    obj = &D_800EC410_game.roomObjs[arg0->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->state = arg0->unk14;
    if (arg0->unk8 == 0) {
        e = obj->model;
        if (e >= 0) {
            D_800B4E24_roomModels[e].areaMask = 0;
        }
    }
    if (arg0->unk14 == 1) {
        e = obj->model;
        if (e >= 0) {
            D_800B4E24_roomModels[e].areaMask = 0xFFFF;
        }
        obj->flags = (obj->flags & 0xFFF0) | 2;
        idx = arg0->unkA;
        arg0->unkE = obj->x;
        arg0->unk10 = obj->y;
        arg0->unk12 = obj->z;
        while (idx >= 0) {
            n = &D_800F4410_gameHi.unk228[idx];
            obj = &D_800F4410_gameHi.unk214[n->roomObj];
            e = obj->model;
            if (e >= 0) {
                D_800B4E24_roomModels[e].areaMask = 0xFFFF;
            }
            idx = n->unkA;
        }
    }
    return 0;
}
