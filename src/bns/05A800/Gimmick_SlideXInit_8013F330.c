#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Cmd {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ u16 unk0E;
} Cmd;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SlideXInit_8013F330(Cmd *g) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 idx;
    u16 x;

    obj = &D_800EC410_game.roomObjs[g->unk04];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    trigger = &D_800EC410_game.spawnEntries[g->unk08];
    if (trigger->state == 0) {
        g->unk02 = 0;
        g->unk06 = 0;
        obj->baseX = obj->x;
    } else {
        g->unk06 = 0;
        g->unk02 = 2;
        x = obj->x + (g->unk0A * g->unk0E);
        idx = obj->model;
        obj->x = x;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posX = x;
        }
    }
    return 0;
}
