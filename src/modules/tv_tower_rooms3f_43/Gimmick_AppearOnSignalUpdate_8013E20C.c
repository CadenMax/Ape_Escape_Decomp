#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state shows the object
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnSignalUpdate_8013E20C(Arg *g) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    if (g->state == 0) {
        e = D_800EC410_game.gimmickEntries + g->watchEntry;
        if (e->state != 0) {
            g->state = 1;
            idx = obj->model;
            obj->flags = obj->flags & 0x7FFF;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
