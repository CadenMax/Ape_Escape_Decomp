#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Glob {
u8 pad0[0x214]; // 0x000
RoomObj *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
u8 pad218[0x228 - 0x218]; // 0x218
SpawnEntry *gimmickEntries;               // Game.gimmickEntries (0x8228)
} Glob;

extern Game D_800EC410_game;
extern Glob D_800F4410_gameHi;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_LinkRunInit_8014134C(SpawnEntry *e) {
    RoomObj *obj;
    SpawnEntry *n;
    s32 idx;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;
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
        idx = e->unkA;
        e->unkE = obj->x;
        e->unk10 = obj->y;
        e->unk12 = obj->z;
        while (idx >= 0) {
            n = &D_800F4410_gameHi.gimmickEntries[idx];
            obj = &D_800F4410_gameHi.roomObjs[n->roomObj];
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFF;
            }
            idx = n->unkA;
        }
    }
    return 0;
}
