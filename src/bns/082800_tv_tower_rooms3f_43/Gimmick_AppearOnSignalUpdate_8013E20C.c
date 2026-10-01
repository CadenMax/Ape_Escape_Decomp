#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnSignalUpdate_8013E20C(Arg *g) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx;

    obj = D_800EC410_game.roomObjs + g->unk4;
    if (g->unk2 == 0) {
        e = D_800EC410_game.spawnEntries + g->unk8;
        if (e->state != 0) {
            g->unk2 = 1;
            idx = obj->model;
            obj->flags = obj->flags & 0x7FFF;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
