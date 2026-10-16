#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct ArgStruct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state shows the object
} ArgStruct;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnSignalInit_8013E120(ArgStruct *g) {
    RoomObj *obj;
    SpawnEntry *ent;
    int i;
    int j;
    int k;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    ent = &D_800EC410_game.gimmickEntries[g->watchEntry];
    if (ent->state != 0) {
        g->state = 1;
        if (obj->flags & 0x8000) {
            i = obj->model;
            if (i >= 0) {
                D_800B4E24_roomModels[i].areaMask = 0;
            }
        } else {
            obj->flags &= 0x7FFF;
            j = obj->model;
            if (j >= 0) {
                D_800B4E24_roomModels[j].areaMask = 0xFFFF;
            }
        }
    } else {
        g->state = 0;
        obj->flags |= 0x8000;
        k = obj->model;
        if (k >= 0) {
            D_800B4E24_roomModels[k].areaMask = 0;
        }
    }
    g->unk6 = 0;
    return 0;
}
