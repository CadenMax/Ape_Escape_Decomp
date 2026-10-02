#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    u16 angle;                          // 0x06 turn about z, 0 .. 0x400 (rot.vz = -angle)
    s16 unk08;
    s16 unk0A;
    s16 model;                          // 0x0C room model turned (-1 = none)
    s16 unk0E;
    s16 unk10;
    s16 watchEntry;                     // 0x12 spawn entry whose non-zero unk6 starts the turn
} Entity;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *g, s32 arg1);

s32 Gimmick_TipUpInit_801408E0(Entity *g) {
    SVECTOR rot;
    RoomObj *obj;
    SpawnEntry *spawn;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    spawn = D_800EC410_game.gimmickEntries + g->watchEntry;
    if (spawn->unk6 != 0) {
        g->angle = 0x400;
        g->state = 1;
        obj->x = obj->baseX - obj->sizeX + 0x40;
        obj->sizeY = obj->sizeY + obj->sizeX * 2;
        obj->sizeX = 0x40;
        rot.vx = rot.vy = 0;
        rot.vz = -g->angle;
        if (g->model >= 0) {
            func_8002FCE0(&rot, D_800B4E24_roomModels[g->model].rotOrMtx);
        }
    } else {
        g->state = 4;
        g->angle = 0;
    }
    return 0;
}
