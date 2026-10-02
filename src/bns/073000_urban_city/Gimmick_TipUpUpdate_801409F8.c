#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    u16 angle;                          // 0x06 turn about z, 0 .. 0x400 (rot.vz = -angle)
    s16 angleStep;                      // 0x08 added to the angle per frame while turning
    s16 unk0A;
    s16 model;                          // 0x0C room model turned (-1 = none)
    s16 unk0E;
    s16 unk10;
    s16 watchEntry;                     // 0x12 spawn entry whose non-zero unk6 starts the turn
} Entity;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *g, s32 arg1);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_TipUpUpdate_801409F8(Entity *g) {
    SVECTOR rot;
    RoomObj *obj;
    SpawnEntry *spawn;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    switch (g->state) {
    case 4:
        spawn = D_800EC410_game.gimmickEntries + g->watchEntry;
        if (spawn->unk6 != 0) {
            g->state = 5;
        }
        break;
    case 5:
        g->angle += g->angleStep;
        if ((s16)g->angle == g->angleStep * 3) {
            Sound_PlaySE_800878D0(0xB7);
        }
        if ((s16)g->angle > 0x400) {
            g->angle = 0x400;
            g->state = 1;
            obj->x = obj->baseX - obj->sizeX + 0x40;
            obj->sizeY = obj->sizeY + obj->sizeX * 2;
            obj->sizeX = 0x40;
            obj->flags &= 0x7FFF;
        }
        rot.vx = rot.vy = 0;
        rot.vz = -g->angle;
        if (g->model >= 0) {
            func_8002FCE0(&rot, D_800B4E24_roomModels[g->model].rotOrMtx);
        }
        break;
    case 3:
        break;
    }
    return 0;
}
