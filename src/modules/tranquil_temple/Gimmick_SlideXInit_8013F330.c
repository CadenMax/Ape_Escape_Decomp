#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Cmd {
    s16 unk00; // 0x00
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 sliding, 2 done
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk06; // 0x06
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    u16 scale;                          // x per unit of the slide counter
    s16 step;                           // slide counter increase per frame
    u16 limit;                          // slide counter end value
} Cmd;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SlideXInit_8013F330(Cmd *g) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 idx;
    u16 x;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    trigger = &D_800EC410_game.gimmickEntries[g->watchEntry];
    if (trigger->state == 0) {
        g->state = 0;
        g->unk06 = 0;
        obj->baseX = obj->x;
    } else {
        g->unk06 = 0;
        g->state = 2;
        x = obj->x + (g->scale * g->limit);
        idx = obj->model;
        obj->x = x;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posX = x;
        }
    }
    return 0;
}
